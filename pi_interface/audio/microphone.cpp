#include "microphone.h"
#include "speaker.h" // needed for the WavHeader
#include "lib/debug.h"

#include <alsa/asoundlib.h>
#include <fstream>

namespace Audio {
    static bool save_wav(const std::string& path, const std::vector<int16_t>& samples) {
        std::ofstream file(path, std::ios::binary);
        if (!file) {
            fprintf(stderr, "File failed to open for saving wav at %s\n", path.c_str()); return false;
        }
        WavHeader header = {
            .chunk_id = {'R', 'I', 'F', 'F'},
            .chunk_size = static_cast<uint32_t>(36 + samples.size() * sizeof(int16_t)), 
            .format = {'W', 'A', 'V', 'E'},
            .sub_chunk1_id = {'f', 'm', 't', ' '},
            .sub_chunk1_size = 16,
            .audio_format = 1,
            .num_channels = NUM_CHANNELS,
            .sample_rate = DESIRED_SAMPLE_RATE,
            .byte_rate = DESIRED_SAMPLE_RATE * NUM_CHANNELS * sizeof(int16_t),
            .block_align = NUM_CHANNELS * sizeof(int16_t),
            .bits_per_sample = 16,
            .sub_chunk2_id = {'d', 'a', 't', 'a'},
            .sub_chunk2_size = static_cast<uint32_t>(samples.size() * sizeof(int16_t)) // no need to multiply by num_channels since it's part of samples
        };

        file.write(reinterpret_cast<const char*>(&header), sizeof(header));
        file.write(reinterpret_cast<const char*>(samples.data()), samples.size() * sizeof(int16_t));
        file.close();
        return !file.fail(); 
    }

    bool record_wav(const std::string& path, uint32_t seconds) {
        // Open device       
        snd_pcm_t* pcm;
        if (snd_pcm_open(&pcm, "plughw:CARD=Device,DEV=0", SND_PCM_STREAM_CAPTURE, 0) < 0) {
            fprintf(stderr, "Opening device failed\n"); return false; 
        }

        if (snd_pcm_set_params(pcm, SND_PCM_FORMAT_S16_LE, 
            SND_PCM_ACCESS_RW_INTERLEAVED, NUM_CHANNELS, 
            DESIRED_SAMPLE_RATE, 1, DESIRED_LATENCY)) {
            fprintf(stderr, "Failed to set parameters for pcm\n"); 
            snd_pcm_close(pcm);
            return false;
        }

        snd_pcm_start(pcm); 
        size_t total_frames = seconds * DESIRED_SAMPLE_RATE;
        std::vector<int16_t> samples(total_frames * NUM_CHANNELS);
        size_t frames_read = 0;
        while (frames_read < total_frames) {
            snd_pcm_sframes_t n = snd_pcm_readi(pcm, samples.data() + frames_read * NUM_CHANNELS, 
                                    total_frames - frames_read);
            if (n < 0) { 
                n = snd_pcm_recover(pcm, n, 1); 
                if (n < 0) { break; } 
                snd_pcm_start(pcm); // may not be on default threshold so use this  
            }
            frames_read += (size_t) n;
        }

        snd_pcm_close(pcm);
        samples.resize(frames_read * NUM_CHANNELS);
        return frames_read > 0 && save_wav(path, samples);
    }
}