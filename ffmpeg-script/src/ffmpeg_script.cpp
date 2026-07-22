#include <print>
#include <iostream>
#include <string>
#include <limits>
#include <array>
// Include Windows-specific header
#ifdef _WIN32
#include <conio.h> 

// Include Linux/macOS-specific headers
#else
#include <termios.h>
#include <unistd.h>
#include <stdio.h>

// Create a custom _getch() function for POSIX systems
int _getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt); // Get current terminal settings
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable buffering and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Apply new settings
    ch = getchar(); // Read the character
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Restore old settings
    return ch;
}
#endif

struct Rgb {
    int red;
    int green;
    int blue;
};
Rgb rainbowColor(std::size_t column, std::size_t width) {
    constexpr std::array<Rgb, 7> colors = {{
        {255, 0, 0},       // red
        {255, 127, 0},     // orange
        {255, 255, 0},     // yellow
        {0, 255, 0},       // green
        {0, 255, 255},     // cyan
        {0, 0, 255},       // blue
        {148, 0, 211}      // violet
    }};

    if (width <= 1 || column >= width - 1) {
        return colors.back();
    }

    const double position =
        static_cast<double>(column) / static_cast<double>(width - 1) * 6.0;
    const std::size_t segment = std::min(
        static_cast<std::size_t>(position), colors.size() - 2);
    const double blend = position - static_cast<double>(segment);

    return {
        static_cast<int>(colors[segment].red +
                         (colors[segment + 1].red - colors[segment].red) * blend),
        static_cast<int>(colors[segment].green +
                         (colors[segment + 1].green - colors[segment].green) * blend),
        static_cast<int>(colors[segment].blue +
                         (colors[segment + 1].blue - colors[segment].blue) * blend)
    };
}
void printRainbow(std::string_view art) {
    std::size_t logoWidth = 0;
    std::size_t currentLineWidth = 0;
    for (const char character : art) {
        if (character == '\n') {
            logoWidth = std::max(logoWidth, currentLineWidth);
            currentLineWidth = 0;
        } else {
            ++currentLineWidth;
        }
    }
    logoWidth = std::max(logoWidth, currentLineWidth);

    std::size_t column = 0;
    for (const char character : art) {
        if (character == '\n') {
            std::cout << '\n';
            column = 0;
            continue;
        }

        if (character != ' ') {
            const Rgb color = rainbowColor(column, logoWidth);
            std::cout << "\033[38;2;" << color.red << ';' << color.green << ';'
                      << color.blue << 'm' << character;
        } else {
            std::cout << character;
        }
        ++column;
    }

    std::cout << "\033[0m\n";
}

void logo(){
    printRainbow(R"( 
 _____ _____ _      ____  _____ _____    ____  ____  ____  _  ____  _____ 
/   _//   _// \__/|/  __\/  __//  __/   / ___\/   _\/  __\/ \/  __\/__ __\
|  __\|  __\| |\/|||  \/||  \  | |  _ . |    \|  /  |  \/|| ||  \/|  / \  
| |   | |   | |  |||  __/|  /_ | |_//   \___ ||  \__|    /| ||  __/  | |  
\_/   \_/   \_/  \|\_/   \____\\____\   \____/\____/\_/\_\\_/\_/     \_/  
                          
 )");
}

int main(){
    #ifdef _WIN32
    std::system("cls");
    #else
    std::system("clear");
    #endif
    logo();

    //Path variables for input and output files
    std::string inputPath, outputPath;
    std::print("Enter File Path: ");
    std::getline(std::cin,inputPath);
    std::cout << std::endl;
    
    do {
        std::print("Output File (NAME-ONLY): ");
        std::getline(std::cin,outputPath);
        outputPath = "~/Videos/" + outputPath;
        if (outputPath.empty()) {
            std::cout << "\e[1mPlease enter a valid file name.\e[0m" << std::endl;
        }
    } while (outputPath.empty());
    std::print("\033[31m\e[1mOutput directory will be your Videos/ folder.\e[0m\n");
    std::cout << std::endl;


    //Codec Selection Logic
    std::string codec;
    std::print("Choose Video Codec \n");
    std::cout << "Original (Hit Enter), H.264, H.265, AV1: ";
    std::getline(std::cin,codec);
    std::cout << std::endl;
    if (codec.empty()) {
        codec = "Original"; 
    }
    else if (codec != "H.264" && codec != "h.264" && codec != "H264" && codec != "h264" &&
        codec != "H.265" && codec != "h.265" && codec != "H265" && codec != "h265" &&
        codec != "AV1" && codec != "av1" && codec != "aV1" && codec != "Av1") {
        std::cout << "Invalid codec.\n";
        return 1;
    }


    //Extension Selection Logic
    std::string extension;
    std::print("Choose Output extension (File Extension) \n");
    std::cout << "Original (Hit Enter), MP4, MKV, MOV, AVI: ";
    std::getline(std::cin,extension);
    if (extension.empty()) {
        size_t dot = inputPath.find_last_of('.');
        extension = inputPath.substr(dot + 1);
        if (!extension.empty() &&
            (extension.back() == '\'' || extension.back() == '"'))
        {
            extension.pop_back();
        }   
    }
    else if (extension != "MP4" && extension != "mp4" &&
        extension != "MKV" && extension != "mkv" &&
        extension != "MOV" && extension != "mov" &&
        extension != "AVI" && extension != "avi") {
        std::cout << "Invalid extension.\n";
        return 1;
    }
    std::cout << std::endl;


    //CRF Selection Logic
    std::string crf;
    if (codec == "H.264" || codec == "h.264" || codec == "H264" || codec == "h264") {
        std::print("-- CRF Values -- \n");
        std::cout << "For TRUE LOSSLESS, use 0 (Not Recommended).\n" 
        << "For visually lossless, use 17-20.\n" 
        << "For great quality and normal file size, use 22-26.\n"
        << "For smaller file size, use 30-33.\n" << std::endl;
    }
    else if (codec == "H.265" || codec == "h.265" || codec == "H265" || codec == "h265") {
        std::print("-- CRF Values -- \n");
        std::cout << "For TRUE LOSSLESS, use 0 (Not Recommended).\n" 
        << "For visually lossless, use 22-24.\n" 
        << "For great quality and normal file size, use 27-29.\n"
        << "For smaller file size, use 33-35.\n" << std::endl;
    }
    else if (codec == "AV1" || codec == "av1" || codec == "aV1" || codec == "Av1") {
        std::print("-- CRF Values -- \n");
        std::cout << "For visually lossless, use 18-25.\n"
        << "For excellent quality and reasonable size, use 28-34.\n"
        << "For smaller file size, use 35-45.\n"
        << std::endl;
    }
    else if (codec == "Original") {
        std::cout << "CRF is not required for the original codec." << std::endl;
    }
    else {
        std::cout << "Invalid Format. Please choose a valid format." << std::endl;
        return 1;
    }

    if (codec != "Original") {
        std::print("Enter Desired CRF Value: ");
        std::getline(std::cin,crf); 
        std::cout << std::endl;
    }

    // Additional Filters Logic
    std::string confirm = "n";
    std::print("Would you like to see additional filter options? (y/N): ");
    std::cin >> confirm;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore the newline character left in the input buffer
    int filterChoice;
    if(confirm == "y" || confirm == "Y") {
        std::cout << "Additional Filters:\n";
        std::cout << "Enter '1' for Redacting Video\n";
        std::cout << "Enter '2' for Muting Audio\n";
        std::cout << "Enter '3' for Changing FPS\n";
        std::cout << "Enter '4' for Changing Resolution\n";
        std::cout << "Enter '5' for Gaussian Blur\n";
        std::cout << "Enter '6' for Vertical Flip\n";
        std::cout << "Enter '7' for Horizontal Flip\n";
        std::cout << "Enter '8' for Rotating Video\n";
        std::print("Enter your choice: ");

        std::cin >> filterChoice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    else if(confirm == "n" || confirm == "N") {
        std::cout << "No additional filters will be applied.\n";
    }
    else {
        std::cout << "Invalid input. No additional filters will be applied.\n";
    }

    
    //Start building the command string based on user input
    std::string command = "ffmpeg -y -i \"" + inputPath + "\"";

    //BUILDS CODEC BLOCKS
    if (codec == "H.264" || codec == "h.264" || codec == "H264" || codec == "h264") {
        command = command + " -c:v libx264 ";
    }
    else if (codec == "H.265" || codec == "h.265" || codec == "H265" || codec == "h265") {
        command = command + " -c:v libx265 ";
    }
    else if (codec == "AV1" || codec == "av1" || codec == "aV1" || codec == "Av1") {
        command = command + " -c:v libaom-av1 ";
    }
    else if (codec == "Original") {
        command = command + " -c:v copy ";
    }

    //BUILDS CRF BLOCKS
    if (!crf.empty()) {
        command = command + "-crf " + crf + " ";
    }

    //BUILDS FILTER BLOCKS
    if (filterChoice == 1) {
        command = command + "-vn ";
    }
    else if (filterChoice == 2) {
        command = command + "-an ";
    }
    else if (filterChoice == 3) {
        std::print("Enter desired FPS: ");
        std::string fps;
        std::cin >> fps;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        command = command + "-r " + fps + " ";
    }
    else if (filterChoice == 4) {
        std::print("Enter desired resolution (e.g., 1920x1080): ");
        std::string resolution;
        std::cin >> resolution;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        command = command + "-vf "+ "scale=" + resolution + " ";
    }
    else if (filterChoice == 5) {
        std::print("Enter desired blur strength: ");
        std::string blurStrength;
        std::cin >> blurStrength;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        command = command + "-vf " + "gblur=sigma=" + blurStrength + " ";
    }
    else if (filterChoice == 6) {
        command = command + "-vf vflip ";
    }
    else if (filterChoice == 7) {
        command = command + "-vf hflip ";
    }
    else if (filterChoice == 8) {
        std::print("Enter rotation angle in degrees: ");
        float rotationAngle;
        std::cin >> rotationAngle;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        command = command + "-vf " + "rotate=" + std::to_string(rotationAngle * 0.0174532925199433) + " ";
    }

    std::cout << "\n-----------------------------------------------------------------\n";
    std::print("\033[31m\e[1mThis program will not ask for confirmation beyond this point. \nIf output file already exists, it will be overwritten forcefully.\e[0m\n");
    std::cout << "-----------------------------------------------------------------\n";

    
    command = command + outputPath + "." + extension;
    std::cout << "Command: " << command << '\n';

    std::print("Press \e[1mEnter\e[0m to continue or \e[1mESC\e[0m to cancel... \n");
    while (true) {
        int key = _getch(); // Wait for a single key press

        // ASCII 27 is the ESC key
        if (key == 27) {
            std::cout << "\nQuitting..." << std::endl;
            std::cout << "-----------------------------------------------------------------\n";
            return 0; // Exit the program
        }
        // ASCII 13 is Enter on Windows, 10 is Enter on Linux/macOS
        else if (key == 13 || key == 10) {
            std::cout << "Executing..." << std::endl;
            std::cout << "-----------------------------------------------------------------\n";
            break; // Break the loop and continue the rest of the code
        }
    }

    std::system(command.c_str());

    std::print("Would you like to restart the script? (y/N): ");
    std::string restart;
    std::getline(std::cin, restart);
    if (restart == "y" || restart == "Y") {
        std::cout << "Restarting..." << std::endl;
        #ifdef _WIN32
        std::system("cls");
        #else
        std::system("clear");
        #endif
        main(); 
    }
    else {
        std::cout << "Exiting..." << std::endl;
        std::cout << "-----------------------------------------------------------------\n";
        return 1;
    }

    return 0;
}
