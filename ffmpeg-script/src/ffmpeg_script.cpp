#include <cstdlib>
#include <print>
#include <iostream>
#include <string>

void logo(){
    std::cout<< "\033[32m" << R"( 
 _____ _____ _      ____  _____ _____    ____  ____  ____  _  ____  _____ 
/   _//   _// \__/|/  __\/  __//  __/   / ___\/   _\/  __\/ \/  __\/__ __\
|  __\|  __\| |\/|||  \/||  \  | |  _   |    \|  /  |  \/|| ||  \/|  / \  
| |   | |   | |  |||  __/|  /_ | |_//   \___ ||  \__|    /| ||  __/  | |  
\_/   \_/   \_/  \|\_/   \____\\____\   \____/\____/\_/\_\\_/\_/     \_/  
                                                                         
)" << '\n';
}

int main(){
    system("clear");
    logo();


    //Path variables for input and output files
    std::string inputPath, outputPath;
    std::print("Input File Path (Please use quotes if your file has spaces): ");
    std::getline(std::cin,inputPath);
    std::cout << std::endl;
    
    do {
        std::print("Output File NAME-ONLY: ");
        std::getline(std::cin,outputPath);

        if (outputPath.empty()) {
            std::cout << "\e[1mPlease enter a valid file name.\e[om" << std::endl;
        }
    } while (outputPath.empty());
    std::print("\033[31m\e[1mOutput directory will be the current directory.\e[0m\n");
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
        std::cout << "-----------------------------------------------------------------\n";
    }
    else {
        std::cout << "Invalid Format. Please choose a valid format." << std::endl;
        return 1;
    }

    if (codec != "Original") {
        std::print("Enter Desired CRF Value: ");
        std::getline(std::cin,crf); 
        std::cout << std::endl;
        std::cout << "-----------------------------------------------------------------\n";
    }

    // I will surely get back to this, right?
    // char confirm = 'n';                      // Additional Filters Logic
    // std::print("Would you like to see additional filters? (y/N): ");
    // std::cin >> confirm;
    // std::cin.ignore();           // Ignore the newline character
    // if(confirm == 'y' || confirm == 'Y') {
    //     std::cout << "Additional Filters:\n";
    //     std::cout << "Enter '1' for Redacting Video\n";
    //     std::cout << "Enter '2' for Muting Audio\n";
    //     std::cout << "Enter '3' for Changing FPS\n";
    //     std::cout << "Enter '4' for Changing Resolution\n";
    //     std::cout << "Enter '5' for Gaussian Blur\n";
    //     std::cout << "Enter '6' for Sharpen\n";
    //     std::cout << "Enter '7' for Vertical Flip\n";
    //     std::cout << "Enter '8' for Horizontal Flip\n";
    //     std::print("Enter your choice: ");
    //     int filterChoice;
    //     std::cin >> filterChoice;
    // }

    //Start building the command string based on user input
    std::string command = "ffmpeg -y -i \"" + inputPath + "\"";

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

    if (!crf.empty()) {
        command = command + "-crf " + crf + " ";
    }

    std::print("\033[31m\e[1mThis program will not ask for confirmation beyond this point. \nIf output file already exists, it will be overwritten forcefully.\e[0m\n");
    std::cout << "-----------------------------------------------------------------\n";

    command = command + outputPath + "." + extension;
    std::cout << "Command: " << command << '\n';

    // std::print("Press \e[1mEnter\e[0m to continue or \e[1mCTRL+C\e[0m to cancel... \n");
    std::system(command.c_str());

    return 0;
}