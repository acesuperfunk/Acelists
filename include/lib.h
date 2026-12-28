#ifndef LIB_H
#define LIB_H

#include <iostream>
#include <chrono>
#include <thread>
#include "termcolor.hpp" 
#include <vector>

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
std::string makeAllCaps(const std::string& kword); //make the keyword all caps
std::string makeReverse(const std::string& kword); //reverses the word
std::string makefirstletterCapital(const std::string& kword);  //makes the first letter capital
std::string addNums1to9(const std::string& kword, int func_i); //adds singular numbers 
std::string addNums1to9cont(const std::string& kword, int func_i); //adds continuus numbers
std::string checkDate_inp(); 
std::string addEx(const std::string& kword); //adds ! tp the end of each word (! different from leet_i)
std::string leet_a(const std::string& kword); //replaces a = 4
std::string leet_e(const std::string& kword); //replaces e = 3
std::string leet_i(const std::string& kword); //replaces i = 1
std::string leet_o(const std::string& kword); //replaces o = 0
std::string leet_s(const std::string& kword); //replaces s = 2
std::string leet_full(const std::string& kword); //combinations of all the above
std::vector<std::string> slidingCapsVariants(const std::string& kword); //random cap.
void applySlidingCaps(std::vector<std::string>& mainList);

#endif //LIB_H
