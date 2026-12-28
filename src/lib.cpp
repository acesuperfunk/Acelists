#include "../include/lib.h"
#include "../include/termcolor.hpp" 
#include <cstdlib>
#include <iostream>
//#include <fstream>
#include <filesystem>
#include <chrono>
#include <ostream>
#include <stdexcept>
#include <thread>
#include <algorithm> // for using transform
#include <cctype> // for using toupper

using string_t = std::string; //unused yet

void print_animated(const std::string& text, int delay) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }
    std::cout << std::endl;
}

void errorLog(int state, const std::string& text){
    //ALWAYS REMEMBER CERR STARTS NEXT LINE INCLUDE \n on end
    //Minor = yellow ~~~ 0
    //Fatal = red ~~~ 1
    if(state == 0) {
        std::cout << termcolor::yellow << "error: " << termcolor::reset;
        std::cerr << text << std::endl;
    } else if(state == 1) {
        std::cout << termcolor::red << "fatal error: " << termcolor::reset;
        std::cerr << text << std::endl;
    }
    //default:
    //std::cerr << "Wrong state number";
}



void consoleLog(int type, const std::string& message) {
    if(type == STATIC) {
        //std::cout << termcolor::bright_magenta;
        std::cout << "[" << termcolor::bright_magenta << "*" << termcolor::reset << "] " << message << std::endl;
        //std::cout << termcolor::reset;
        //std::cout << termcolor::magenta << "[*] ";
        //std::cout << message << termcolor::reset << std::endl;
    } else if(type == NON_STATIC) {
        //message could be left blanc
        std::cout << "[" << termcolor::bright_magenta << "~" << termcolor::reset << "] " << message << std::endl;
        int i = 0;
        while(i<3) {
            std::cout << "." << std::flush;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            i++;
        };
        //std::cout << termcolor::reset;
        std::cout << std::endl;
    } else
        std::cout << "~$ " /* messageshould be left blanc*/;

}

void logo_intro(){
    constexpr int animateDelay { 5 };
    const std::string lgstr1 { "  ▄▄▄·  ▄▄· ▄▄▄ .▄▄▌  ▪  .▄▄ · ▄▄▄▄▄.▄▄ · \n"}; print_animated(lgstr1, animateDelay);
    const std::string lgstr2 { "▐█ ▀█ ▐█ ▌▪▀▄.▀·██•  ██ ▐█ ▀. •██  ▐█ ▀.  \n"}; print_animated(lgstr2, animateDelay);
    const std::string lgstr3 { "▄█▀▀█ ██ ▄▄▐▀▀▪▄██▪  ▐█·▄▀▀▀█▄ ▐█.▪▄▀▀▀█▄ \n"}; print_animated(lgstr3, animateDelay);
    const std::string lgstr4 { "▐█ ▪▐▌▐███▌▐█▄▄▌▐█▌▐▌▐█▌▐█▄▪▐█ ▐█▌·▐█▄▪▐█ \n"}; print_animated(lgstr4, animateDelay);
    const std::string lgstr5 { " ▀  ▀ ·▀▀▀  ▀▀▀ .▀▀▀ ▀▀▀ ▀▀▀▀  ▀▀▀  ▀▀▀▀  \n"}; print_animated(lgstr5, animateDelay);
    //const std::string lgstr6 { "      `\\^^^made by shurikkenn$$$$ \n"}; print_animated(lgstr6, animateDelay);
}

void menu(bool isRepeated){
    //Menu fucn to be used at startup or when the script is finished
    //
    if(!isRepeated){
        logo_intro();
        //consoleLog(NON_STATIC, ""); //Initial launch
        consoleLog(STATIC, "\n(^_^) Welcome");
        //credits and legal notice
        consoleLog(STATIC, "----------MENU----------");
        consoleLog(STATIC, "---wordlist generators---");
        consoleLog(STATIC, "1) exhaustive");
        consoleLog(STATIC, "2) quick");
        consoleLog(STATIC, "---other---"); //continue to program
        consoleLog(STATIC, "3) help"); //produce help message
        consoleLog(STATIC, "0) bye"); //exit
    } else {
        consoleLog(STATIC, "----------MENU----------");
        consoleLog(STATIC, "---wordlist generators---");
        consoleLog(STATIC, "1) exhaustive");
        consoleLog(STATIC, "2) quick");
        consoleLog(STATIC, "---other---"); //continue to program
        consoleLog(STATIC, "3) help"); //produce help message
        consoleLog(STATIC, "0) bye");
    }
}

short getUserOpt(){
    short uOpt {};
    consoleLog(USER_INPUT, "");
    std::cin >> uOpt;
    if(std::cin.fail()){
        errorLog(1, "cin fail");
        std::cerr << "cin fail on user opt";
        std::exit(1);
    }
    while(uOpt <0 || uOpt > 3){
        errorLog(0, "invalid menu option...\nplease choose from the menu");
        menu(true);
        consoleLog(USER_INPUT, "");
        std::cin >> uOpt;
    }
    return uOpt;
}

std::string checkKeyword_inp(){
    std::string tmp {};
    try{
        std::cin >> tmp;
    } catch(const std::invalid_argument& error){
        errorLog(0, nullstr);
        std::cerr << error.what();
        std::exit(1);
    }
    return tmp;
}

std::string makeAllCaps(const std::string& kword){
    std::string kword_tmp { kword }; //cant turn to uppercase a const so i copied to this var
    try{
        transform(kword_tmp.begin(), kword_tmp.end(), kword_tmp.begin(), ::toupper); //transform to uppercase
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

std::string makeReverse(const std::string &kword) {
    std::string kword_tmp { kword }; //kword_tmp will be used for every func
    try{
        std::reverse(kword_tmp.begin(), kword_tmp.end()); //word reversed
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}
std::string makefirstletterCapital(const std::string& kword) {
    std::string kword_tmp { kword };
    try{
        kword_tmp[0] = std::toupper(kword_tmp[0]);
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

std::string addNums1to9(const std::string& kword, int func_i){
    //std::string kword_tmp = kword;
    return (kword + std::to_string(func_i));
}

std::string addNums1to9cont(const std::string& kword, int func_i){
    std::string temp {};
    for(int j=0;j<=func_i;j++){
        temp = temp + std::to_string(j);
        //temp = std::string::append(std::to_string(j)); //faster less memory
    }
    return (kword+temp);
}

std::string checkDate_inp(){
    std::string date_tmp { nullstr };
    std::cin >> date_tmp;
    while(std::wcin.fail()) {
        errorLog(0, "(0_0) input error..");
        consoleLog(STATIC, "try again...");
        consoleLog(USER_INPUT, nullstr);
        std::cin >> date_tmp;
    }
    return date_tmp;
}

std::string addEx(const std::string& kword){
    return (kword + "!"); //must be made append
}

void helpSection(){
    std::cout << termcolor::bright_red << "     ▄▄▄·  ▄▄· ▄▄▄ .▄▄▌  ▪  .▄▄ · ▄▄▄▄▄.▄▄ ·" << std::endl;
    std::cout << termcolor::bright_grey << "    ▐█ ▀█ ▐█ ▌▪▀▄.▀·██•  ██ ▐█ ▀. •██  ▐█ ▀." << std::endl;
    std::cout << termcolor::bright_red << "    ▄█▀▀█ ██ ▄▄▐▀▀▪▄██▪  ▐█·▄▀▀▀█▄ ▐█.▪▄▀▀▀█▄" << std::endl;
    std::cout << termcolor::bright_grey << "    ▐█ ▪▐▌▐███▌▐█▄▄▌▐█▌▐▌▐█▌▐█▄▪▐█ ▐█▌·▐█▄▪▐█" << std::endl;
    std::cout << termcolor::bright_red << "     ▀  ▀ ·▀▀▀  ▀▀▀ .▀▀▀ ▀▀▀ ▀▀▀▀  ▀▀▀  ▀▀▀▀ " << std::endl;
    std::cout << termcolor::bright_magenta << "acelists " << termcolor::reset << "is a free, open source, " << termcolor::bright_cyan << "password wordlist generator" << std::endl;;
    std::cout << termcolor::reset << "currently in development!!" << std::endl;
    std::cout << termcolor::bright_magenta << "version 1.14" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(350));
    std::cout << termcolor::bright_red << "\n\t    LEGAL NOTICE    \n" << std::endl;
    std::cout << termcolor::bright_red << "this script is not meant to be used for illegal activities such as unauthorised password cracking" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(350));
    std::cout << termcolor::reset << "-----features-----" << std::endl;
    consoleLog(STATIC, "exhaustive");
    std::cout << "--- exhaustive wordlist with all features enabled, all possible password combinations" << std::endl;
    consoleLog(STATIC, "quick");
    std::cout << "--- smaller, more efficient wordlist with less possible password combinations" << std::endl;
    std::cout << "\n" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    std::cout << termcolor::reset;
}

//-----------------EXCEPTIONS-----------------------

void cinExcept(){
    if(std::cin.fail()){
        throw std::invalid_argument("cin fail");
    }
}


//-----------------FILES-----------------------------

std::string checkFIlename_val(){
    std::string filename_tmp {};
    consoleLog(USER_INPUT, "");
    std::cin >> filename_tmp;
    if(std::cin.fail()){
        errorLog(1, "cin fail");
        std::cerr << "cin fail on user opt";
        std::exit(1);
    }
    if(filename_tmp == "0")
        filename_tmp = "wordlist";
    //check if it contains illegal characters
    //if not continue else re-request
    return filename_tmp;
}

bool checkifFileExists(const std::string& filename){
    if(std::filesystem::exists(filename)){
        return true;
    } else
        return false;
}