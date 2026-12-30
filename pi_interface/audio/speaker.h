#pragma once

#include <string>
#include <cstdint>
#include <vector>
// interface for outputting something
// responsible for also tuning a waveform as needed later on
namespace Audio {
    constexpr uint32_t DESIRED_LATENCY = 100'000;
    constexpr uint32_t PERIODS = 4;  
    // https://ccrma.stanford.edu/courses/422-winter-2014/projects/WaveFormat/ 
    struct [[gnu::packed]] WavHeader {
        char chunk_id[4]; // big endian
        uint32_t chunk_size;
        char format[4];
        char sub_chunk1_id[4];
        uint32_t sub_chunk1_size;
        uint16_t audio_format;
        uint16_t num_channels;
        uint32_t sample_rate;
        uint32_t byte_rate;
        uint16_t block_align;
        uint16_t bits_per_sample;
        char sub_chunk2_id[4];
        uint32_t sub_chunk2_size; 
    };

    struct Wav {
        uint16_t channels;
        uint16_t num_bits;
        uint32_t sample_rate;
        std::vector<int16_t> samples;  
    };
    bool play_wav(const std::string &path, bool amplify = false);
    static_assert(sizeof(WavHeader) == 44, "Size of Wavheader"); 
}
