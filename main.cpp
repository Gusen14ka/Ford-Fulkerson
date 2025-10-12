#include "FordFulkerson.hpp"
#include "Logger.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <filesystem>

std::string getProjectRoot() {
    return std::filesystem::current_path().parent_path().string();
}

int main() {
    std::string projectRoot = getProjectRoot();
    Logger& logger = Logger::getInstance();
    logger.setLogToConsole(true);
    
    logger.setLogToFile(true);
    logger.setLogFile("log.txt");
    

    while(true){
        std::string inputPath, outputPath;
        std::cout << "Enter input file path: ";
        std::cin >> inputPath;
        std::cout << "Enter output file path: ";
        std::cin >> outputPath;

        std::string fullInputPath = projectRoot + "\\" + inputPath;
        std::string fullOutputPath = projectRoot + "\\" + outputPath;

        logger.info("Ford-Fulkerson application started", "Main");

        std::ifstream fin(fullInputPath);
        if (!fin) {
            logger.error("Failed to open input file: " + fullInputPath, "Main");
            return 1;
        }

        unsigned n;
        fin >> n;
        std::vector<std::vector<long>> C(n, std::vector<long>(n, 0));
        for (unsigned i = 0; i < n; ++i) {
            for (unsigned j = 0; j < n; ++j) {
                fin >> C[i][j];
            }
        }

        unsigned s, t;
        fin >> s >> t;
        fin.close();

        logger.info("Graph successfully read from file", "Main");

        auto [F, maxFlow] = ford_fulkerson(C, s, t);

        logger.info("Algorithm finished", "Main");
        logger.info("Maximum flow: " + std::to_string(maxFlow), "Main");

        std::cout << "Maximum flow: " << maxFlow << "\n";
        std::cout << "Flow matrix F:\n";
        for (const auto& row : F) {
            for (auto val : row) {
                std::cout << val << " ";
            }
            std::cout << "\n";
        }

        std::ofstream fout(fullOutputPath);
        if (!fout) {
            logger.error("Failed to create output file: " + fullOutputPath, "Main");
            return 1;
        }

        fout << "Maximum flow: " << maxFlow << "\n";
        fout << "Flow matrix F:\n";
        for (const auto& row : F) {
            for (auto val : row) {
                fout << val << " ";
            }
            fout << "\n";
        }
        fout.close();

        logger.info("Result successfully written to output file: " + outputPath, "Main");

        std::string continueAnswer;
        std::cout << "Do you want to continue? (y/n):";
        std::cin >> continueAnswer;
        std::transform(continueAnswer.begin(), continueAnswer.end(), continueAnswer.begin(),
                   [](unsigned char c){ return std::tolower(c); });
        if(continueAnswer == "yes" || continueAnswer == "y"){
            logger.info("Pipeline start again", "Main");
            continue;
        }
        logger.info("Pipeline has ended", "Main");
        break;
    }

    
    

    return 0;
}
