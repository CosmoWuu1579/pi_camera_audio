#include "speaker.h"

#include "lib/debug.h"
#include <alsa/asoundlib.h>
#include <vector>
#include <fstream>
#include <cstring>
#include <algorithm>
#include <cstdlib>
// *** All of the code here assumes that waveforms are 16 bits LE
namespace Audio {
    void amplify(std::vector<int16_t>& samples, float factor) {
        printf("*** amplifying by %f\n", factor);
        for (int16_t& s : samples) {
            float new_s = s * factor; 
            s = std::clamp(new_s, -32768.0f, 32767.0f);
        }
    }

    void normalize(std::vector<int16_t>& samples) {
        int peak = 0;
        for (int16_t s : samples) { peak = std::max(peak, std::abs((int) s)); }
        if (peak > 0) { amplify(samples, std::min(32767.0f/ peak, 10.0f)); }
    }

    static bool load_wav(const std::string &path, Wav& wav) {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) { PANIC("Bad path for loading wav"); return false; }
        WavHeader header;
        file.read(reinterpret_cast<char*>(&header), sizeof(WavHeader));
        if (!file) { return false; }
        wav.channels = header.num_channels;
        wav.sample_rate = header.sample_rate;
        wav.num_bits = header.bits_per_sample;
        if (!(std::strncmp(header.chunk_id, "RIFF", 4) == 0 && 
                std::strncmp(header.format, "WAVE", 4) == 0 &&
                std::strncmp(header.sub_chunk1_id, "fmt ", 4) == 0 &&
                std::strncmp(header.sub_chunk2_id, "data", 4) == 0)) {
            fprintf(stderr, "Bad wav form %s\n", path.c_str()); return false;
        }
        if (!(header.audio_format == 1 && 
                header.bits_per_sample == 16 &&
                header.num_channels != 0)) {
            fprintf(stderr, "Bad wav form for formatting %s\n", path.c_str()); return false;
        } 
        wav.samples = std::vector<int16_t>(header.sub_chunk2_size / sizeof(int16_t)); // re initialize vector
        file.read(reinterpret_cast<char*>(wav.samples.data()), header.sub_chunk2_size);
        if (!file) { return false; }
        return true; 
    }

    bool play_wav(const std::string &path, bool amplify) {
        Wav wav; 
        if (!load_wav(path, wav)) {
            fprintf(stderr, "Bad frame for path %s\n", path.c_str()); return false; 
        }

        if (amplify) {
            normalize(wav.samples);
        }
        // Open device
        snd_pcm_t *pcm;
        if (snd_pcm_open(&pcm, "plughw:CARD=MAX98357A,DEV=0", 
                SND_PCM_STREAM_PLAYBACK, 0) < 0) { // SND_PCM_STREAM_PLAYBACK means ur playing the audio
            fprintf(stderr, "Opening device failed\n"); return false; 
        }

        // Set hardware parameters
        {
            auto check = [](int err) {
                if (err < 0) {
                    PANIC("Error in setting up pcm %d, %s\n", err, snd_strerror(err));
                }
            };

            snd_pcm_hw_params_t* hw_params;
            snd_pcm_hw_params_alloca(&hw_params);

            uint32_t buffer_time = DESIRED_LATENCY;
            uint32_t period_time = DESIRED_LATENCY / PERIODS;
            check(snd_pcm_hw_params_any(pcm, hw_params)); // initializes the parameters 
            check(snd_pcm_hw_params_set_rate_resample(pcm, hw_params, 1)); // allows for resampling
            check(snd_pcm_hw_params_set_access(pcm, hw_params, SND_PCM_ACCESS_RW_INTERLEAVED)); // default way for kernel driver
            check(snd_pcm_hw_params_set_format(pcm, hw_params, SND_PCM_FORMAT_S16_LE)); // our waveforms are 16 bits ig
            check(snd_pcm_hw_params_set_channels(pcm, hw_params, wav.channels));
            check(snd_pcm_hw_params_set_rate(pcm, hw_params, wav.sample_rate, 0)); // need to match source or will be slow/sped 
            // buffer_time is how long it takes to play the buffer.
            // period_time is how often we add frames to the buffer
            check(snd_pcm_hw_params_set_buffer_time_near(pcm, hw_params, &buffer_time, nullptr)); // setting up latency 
            check(snd_pcm_hw_params_set_period_time_near(pcm, hw_params, &period_time, nullptr));

            check(snd_pcm_hw_params(pcm, hw_params)); 
            snd_pcm_uframes_t buffer_size, period_size;
            check(snd_pcm_hw_params_get_buffer_size(hw_params, &buffer_size));
            check(snd_pcm_hw_params_get_period_size(hw_params, &period_size, nullptr));
            snd_pcm_sw_params_t* sw_params;
            snd_pcm_sw_params_alloca(&sw_params);
            check(snd_pcm_sw_params_current(pcm, sw_params));     // start from the defaults
            
            check(snd_pcm_sw_params_set_start_threshold(pcm, sw_params, (buffer_size / period_size) * period_size));
            check(snd_pcm_sw_params_set_avail_min(pcm, sw_params, period_size));
            check(snd_pcm_sw_params(pcm, sw_params)); 
        }

        // Write the frames
        size_t total_frames = wav.samples.size() / wav.channels;
        size_t frames_written = 0; 
        while (frames_written < total_frames) {
            snd_pcm_sframes_t n = snd_pcm_writei(pcm, 
                wav.samples.data() + frames_written * wav.channels, 
                total_frames - frames_written); 
            if (n < 0) { n = snd_pcm_recover(pcm, n, 1); }
            if (n < 0) { break; } 
            frames_written += (size_t) n;
        }

        // drain and close
        snd_pcm_drain(pcm);
        snd_pcm_close(pcm);
        return frames_written == total_frames; 
    }
}