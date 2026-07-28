#include "Menu.h"
#include <exception>
#include <iostream>
int main(){try{Menu menu;menu.run();return 0;}catch(const std::exception&error){std::cerr<<"Fatal error: "<<error.what()<<"\n";return 1;}}
