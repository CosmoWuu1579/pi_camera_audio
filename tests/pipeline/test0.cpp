#include "pi_interface/infra/run.h"

#include <fstream>
#include <filesystem>
#include <iostream>
int main() {
    std::ifstream env_file(".env");
    std::string ip; 
    std::getline(env_file, ip);
    Pipeline::run_pipeline(17, 16, ip, 8000);
    printf("Finished. Returning\n");
    return 0;
}