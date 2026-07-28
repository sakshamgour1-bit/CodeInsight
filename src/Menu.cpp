#include "Menu.h"
#include "Utils.h"
#include <iostream>

void Menu::dashboard()const{Utils::clearScreen();Utils::color(Utils::Color::Cyan);std::cout<<R"(
   _____          _      _____           _       _     _
  / ____|        | |    |_   _|         (_)     | |   | |
 | |     ___   __| | ___  | |  _ __  ___ _  __ _| |__ | |_
 | |    / _ \ / _` |/ _ \ | | | '_ \/ __| |/ _` | '_ \| __|
 | |___| (_) | (_| |  __/_| |_| | | \__ \ | (_| | | | | |_
  \_____\___/ \__,_|\___||_____|_| |_|___/_|\__, |_| |_|\__|
                                              __/ |
                                             |___/
)";Utils::color(Utils::Color::Default);std::cout<<"                 Learn | Analyze | Improve\n";Utils::line('=');}
void Menu::about()const{Utils::clearScreen();Utils::title("About CodeInsight");std::cout<<"CodeInsight is a C++17 console companion for learning algorithms,\nvisualizing their decisions, checking C++ source with transparent\nrule-based heuristics, and comparing sort performance.\n\nVersion 1.0.0 | No external dependencies\n";Utils::pause();}
void Menu::run(){for(;;){dashboard();std::cout<<"\n1. Learn Algorithms\n2. Visualize Algorithms\n3. Static Code Analyzer\n4. Performance Lab\n5. About\n6. Exit\n\n";switch(Utils::readInt("Select an option: ",1,6)){case 1:algorithms_.learnMenu();break;case 2:algorithms_.visualizerMenu();break;case 3:analyzer_.run();break;case 4:performance_.run();break;case 5:about();break;default:std::cout<<"\nThank you for using CodeInsight.\n";return;}}}
