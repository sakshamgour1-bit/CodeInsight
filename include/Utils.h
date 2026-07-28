#pragma once
#include <string>
#include <vector>

class Utils {
public:
    enum class Color { Default, Cyan, Green, Yellow, Red, Magenta, Bold };
    static void clearScreen();
    static void pause(const std::string& prompt = "Press Enter to continue...");
    static void color(Color color);
    static void title(const std::string& text);
    static void line(char ch = '-', int width = 72);
    static void printArray(const std::vector<int>& values, const std::string& label = "Array");
    static std::vector<int> readIntArray(const std::string& prompt);
    static int readInt(const std::string& prompt, int minimum, int maximum);
    static std::string readLine(const std::string& prompt);
    static std::vector<int> randomArray(std::size_t size, int minimum = 1, int maximum = 10000);
    static std::string trim(const std::string& value);
    static bool isIdentifier(const std::string& value);
};
