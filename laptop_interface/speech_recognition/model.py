import librosa
import numpy as np
import soundfile as sf
import torch
import whisper 
import argparse

class Whisper:
    NUM_FILTERS = 80
    DESIRED_SAMPLING_RATE = 16_000
    MAX_DURATION = 30
    WINDOW_LENGTH = 400 
    DESIRED_SAMPLES = DESIRED_SAMPLING_RATE * MAX_DURATION
    HOP_LENGTH = 160

    @staticmethod
    def load_waveform(path : str) -> torch.tensor:
        """ 
        Processes a waveform including loading, averaging channels, 
        resampling, padding or trimming to 30 seconds
        
        Input: path : str - The path to the waveform
        Output: torch.tensor the waveform ready to be used
        """
        audio, sr = sf.read(path, dtype = "float32")
        if audio.ndim == 2: # average channels
            audio = np.mean(audio, axis = 1) 
        if sr != Whisper.DESIRED_SAMPLING_RATE: # resample
            audio = librosa.resample(audio, orig_sr=sr, target_sr=Whisper.DESIRED_SAMPLING_RATE)
        audio = audio[:Whisper.DESIRED_SAMPLES] # trim
        audio = np.pad(audio, (0, Whisper.DESIRED_SAMPLES - len(audio))) # pad
        return torch.tensor(audio, dtype=torch.float32)

    @staticmethod
    def get_power(audio : torch.tensor) -> torch.tensor:
        """ 
        Returns the power spectrum
        """
        spectrum = torch.stft(audio, n_fft=Whisper.WINDOW_LENGTH, hop_length=Whisper.HOP_LENGTH,
                            window = torch.hann_window(Whisper.WINDOW_LENGTH),
                            return_complex=True)
        spectrum = spectrum[:, : -1] # remove one column??
        power_spectrum = spectrum.abs() ** 2
        return power_spectrum

    @staticmethod
    def apply_mel_filters(num_filters : int, power_spectrum : torch.tensor) -> torch.tensor:
        """ 
        Returns the log mel filters
        """
        filters = librosa.filters.mel(sr = Whisper.DESIRED_SAMPLING_RATE,
                                    n_fft=Whisper.WINDOW_LENGTH, n_mels=num_filters)
        filters = torch.tensor(filters)
        mel = filters @ power_spectrum
        log_mel = torch.log10(mel.clamp(min=1e-10))
        log_mel = torch.maximum(log_mel, log_mel.max() - 8.0)
        log_mel = (log_mel + 4.0) / 4.0
        return log_mel


    def __init__(self, model = "base", device = "cpu"):
        self.model = whisper.load_model(model, device = device)

    def run_model(self, log_mel : torch.tensor, audio : torch.tensor) -> str:
        """ 
        Runs the model and sees how well it does 
        """
        ref = whisper.log_mel_spectrogram(audio)
        print(log_mel.shape, "max diff:", (log_mel - ref).abs().max().item())
        result = self.model.decode(log_mel, whisper.DecodingOptions(fp16=False, language="en"))
        if result.no_speech_prob > 0.6 or result.compression_ratio > 2.4:
            return ""
        print(result.text)
        return result.text

    def run_path(self, path : str):
        audio : torch.tensor = Whisper.load_waveform(path)
        power : torch.tensor = Whisper.get_power(audio)
        log_mel : torch.tensor = Whisper.apply_mel_filters(Whisper.NUM_FILTERS, power)
        text = self.run_model(log_mel, audio)
        return text


def main():
    parser = argparse.ArgumentParser(description= "File to recognize")
    parser.add_argument("filepath", help = "Input file to process")
    model = Whisper()
    args = parser.parse_args(None)
    model.run_path(args.filepath)

if __name__ == "__main__":
    main()