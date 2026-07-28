#include "Utils.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <iostream>
#include <limits>
#include <random>
#include <sstream>

void Utils::clearScreen() { std::cout << "\033[2J\033[H"; }
void Utils::pause(const std::string& prompt) { std::cout << "\n" << prompt; std::string ignored; std::getline(std::cin, ignored); }
void Utils::color(Color c) { const char* codes[] = {"0", "36", "32", "33", "31", "35", "1"}; std::cout << "\033[" << codes[static_cast<int>(c)] << "m"; }
void Utils::title(const std::string& text) { color(Color::Cyan); line('='); std::cout << "  " << text << "\n"; line('='); color(Color::Default); }
void Utils::line(char ch, int width) { std::cout << std::string(static_cast<std::size_t>(width), ch) << "\n"; }
void Utils::printArray(const std::vector<int>& v, const std::string& label) { std::cout << label << " ["; for (std::size_t i=0;i<v.size();++i) std::cout << v[i] << (i+1<v.size()?", ":""); std::cout << "]\n"; }
std::string Utils::trim(const std::string& s) { auto b=std::find_if_not(s.begin(),s.end(),[](unsigned char c){return std::isspace(c);}); auto e=std::find_if_not(s.rbegin(),s.rend(),[](unsigned char c){return std::isspace(c);}).base(); return b<e?std::string(b,e):""; }
std::string Utils::readLine(const std::string& p) { std::cout << p; std::string s; std::getline(std::cin,s); return trim(s); }
int Utils::readInt(const std::string& p,int lo,int hi) { for (;;) { std::string s=readLine(p); std::stringstream ss(s); int n; char extra; if((ss>>n)&&!(ss>>extra)&&n>=lo&&n<=hi)return n; color(Color::Red); std::cout<<"Enter a number from "<<lo<<" to "<<hi<<".\n"; color(Color::Default); } }
std::vector<int> Utils::readIntArray(const std::string& p) { for (;;) { std::string s=readLine(p); std::replace(s.begin(),s.end(),',',' '); std::stringstream ss(s); std::vector<int> out; int n; while(ss>>n)out.push_back(n); std::string rest; if(!out.empty() && !(ss>>rest)) return out; color(Color::Red); std::cout<<"Enter one or more integers separated by spaces or commas.\n"; color(Color::Default); } }
std::vector<int> Utils::randomArray(std::size_t n,int lo,int hi) { std::mt19937 gen(static_cast<unsigned>(std::chrono::high_resolution_clock::now().time_since_epoch().count())); std::uniform_int_distribution<int>d(lo,hi); std::vector<int>v(n); for(int&x:v)x=d(gen);return v; }
bool Utils::isIdentifier(const std::string& s) { if(s.empty()||(!std::isalpha(static_cast<unsigned char>(s[0]))&&s[0]!='_'))return false; return std::all_of(s.begin()+1,s.end(),[](unsigned char c){return std::isalnum(c)||c=='_';}); }
