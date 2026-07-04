#ifndef LIB_H
#define LIB_H

#include <iostream>
#include <chrono>
#include <thread>
#include "bin/include/termcolor.hpp" 

enum CONSOLELOG_TYPES {
    STATIC,
    USER_INPUT,
    NON_STATIC,
};

const std::string nullstr { " " };//mainly to be used with lib.h functions when we dont

void print_animated(const std::string& text, int delay);
void errorLog(int state, const std::string& text);
void consoleLog(int type, const std::string& message);
void logo_intro();
void menu(bool isRepeated);
void helpSection();
short getUserOpt();
std::string checkFIlename_val();
bool checkifFileExists(const std::string& filename);


//in main funcs 
std::string checkKeyword_inp(); //checks for input error
std::string makeAllCaps(const std::string& kword); //make the kword all caps
std::string makeReverse(const std::string& kword); //reverses the word
std::string makefirstletterCapital(const std::string& kword); //pretty self explanatory dawg
std::string addNums1to9(const std::string& kword, int func_i);
std::string addNums1to9cont(const std::string& kword, int func_i);
std::string checkDate_inp();
std::string addEx(const std::string& kword);


#endif //LIB_H
