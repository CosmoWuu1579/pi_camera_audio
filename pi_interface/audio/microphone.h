#pragma once
// interface for taking in something -> responsible for also 
// sending it to other laptop

#include <string>
#include <cstdint>

namespace Audio {
    constexpr uint32_t DESIRED_SAMPLE_RATE = 48'000;
    constexpr uint32_t NUM_CHANNELS = 1; 
    bool record_wav(const std::string& path, uint32_t seconds);
}
