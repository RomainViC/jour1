#include <format>
#include <fstream>
#include <iostream>

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.

int main(int argc, char* argv[]) {
/// count the number of times a depth measurement increases from the previous measurement.
    // program arguments
    if (argc != 2) {
        std::cerr <<  " Please specify a file name " << std::endl;
        return -1;
    }

    // open file
    std::ifstream inputFile;
    inputFile.open(argv[1]);

    // result counter
    int count = 0;

    if (inputFile.is_open()) {
        // get first depth value
        int depth;
        std::string line;
        std::getline(inputFile, line);
        try {
            depth = std::stoi(line);
        }
        catch (std::invalid_argument const& ex) {
            std::cerr << ex.what() << std::endl;
            return -1;
        }

        // iterate over file
        while (std::getline(inputFile, line)) {
            // get next depth value
            int nextDepth;
            try {
                nextDepth = std::stoi(line);
            }
            catch (std::invalid_argument const& ex) {
                std::cerr << ex.what() << std::endl;
                return -1;
            }
            
            if (depth < nextDepth) {
                count++;
            }
            depth = nextDepth;
        }
        inputFile.close();
    }

    // results
    std::cout << std::format("depth increased {} times", count) << std::endl;
    return 0;
    // TIP See CLion help at <a href="https://www.jetbrains.com/help/clion/">jetbrains.com/help/clion/</a>. Also, you can try interactive lessons for CLion by selecting 'Help | Learn IDE Features' from the main menu.
}