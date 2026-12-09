#include "stats.hpp"
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

static void print_opt(const std::string& label, std::optional<double> val) {
    std::cout << "  " << label << ": ";
    if (val.has_value()) {
        std::cout << *val << '\n';
    } else {
        std::cout << "N/A\n";
    }
}

static void run_case(const std::string& name, const std::vector<double>& data) {
    std::cout << "[" << name << "]\n";
    print_opt("mean", stats::mean(data));
    print_opt("median", stats::median(data));
    print_opt("min", stats::min_val(data));
    print_opt("max", stats::max_val(data));
    print_opt("range", stats::range(data));
}

int main(int argc, char* argv[]) {
    if(argc!=2){
        std::cerr << "Usage: " << argv[0] << " <file_path>\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if(!file.is_open()){
        std::cerr << "Error: could not open file '" << argv[1] << "'\n";
        return 1;
    }

    std::vector<double> data;
    double value=0.0;
    while(file >> value){
        data.push_back(value);
    }

    if(!file.eof()){
        std::cerr << "Error: invalid non-numeric data in '" << argv[1] << "'\n";
        return 1;
    }

    if(data.empty()){
        std::cerr << "Error: file '" << argv[1] << "' contains no numbers\n";
        return 1;
    }
    
    run_case(argv[1], data);
    return 0;
}