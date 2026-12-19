#include "chesslib/GameController.h"

#include "string"
#include "iostream"

void print_usage(char *path) {
    std::cout << "Usage: " << path << " [hh, hc] (hh for human-human or hc for human-computer), \n \
                                    [b, w] (what side human plays in human-computer game: black or white)";
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }
    
    chesslib::GameController controller;

    std::string gametype(argv[1]);
    if (gametype == "hh")
        controller.start_human_vs_human();
    else if (gametype == "hc") {
        if (argc < 3) {
            print_usage(argv[0]);
            return 2;
        }
        std::string human_side(argv[2]);
        controller.start_human_vs_computer(human_side == "w");
    } else {
        print_usage(argv[0]);
        return 3;
    }

    return 0;
}