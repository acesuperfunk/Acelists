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
#include <vector> //for random capitalisation

using string_t = std::string; //unused yet

void print_animated(const std::string& text, int delay) {
    for (char c : text) {
        std::cout << c << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(delay));
    }
    std::cout << std::endl;
}

//Errorlog types
//Non-Fatal 0
//Fatal 1*/
void errorLog(int state, const std::string& text){
    //ALWAYS REMEMBER CERR STARTS NEXT LINE INCLUDE \n on end
    //Minor = yellow ~~~ 0
    //Fatal = red ~~~ 1
    if(state == 0) {
        std::cout << termcolor::yellow << "(0_0) error: " << termcolor::reset;
        std::cerr << text << std::endl;
    } else if(state == 1) {
        std::cout << termcolor::red << "(0_^) fatal error: " << termcolor::reset;
        std::cerr << text << std::endl;
    }
}



void consoleLog(int type, const std::string& message) {
    if(type == STATIC) {
        std::cout << "[" << termcolor::bright_magenta << "(^_^)" << termcolor::reset << "] " << message << std::endl;
    } else if(type == NON_STATIC) {
        //message could be left blanc
        std::cout << "[" << termcolor::bright_magenta << "(-_-)" << termcolor::reset << "] " << message << std::endl;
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
        std::cout << termcolor::bright_cyan << "Welcome" << termcolor::reset << std::endl;
        std::cout << "------------" << termcolor::bright_cyan << "MENU" << termcolor::reset << "------------" << std::endl;
        std::cout << "---wordlist generators---" << std::endl;
        std::cout << termcolor::bright_magenta << "1)" << termcolor::reset << " exhaustive" << std::endl;
        std::cout << termcolor::bright_magenta << "2)" << termcolor::reset << " quick" << std::endl;
        std::cout << "---other---" << std::endl;
        std::cout << termcolor::bright_magenta << "3)" << termcolor::reset << " help" << std::endl;
        std::cout << termcolor::bright_magenta << "0)" << termcolor::reset << " exit" << std::endl;
    } else {
        std::cout << "------------" << termcolor::bright_cyan << "MENU" << termcolor::reset << "------------" << std::endl;
        std::cout << "---wordlist generators---" << std::endl;
        std::cout << termcolor::bright_magenta << "1)" << termcolor::reset << " exhaustive" << std::endl;
        std::cout << termcolor::bright_magenta << "2)" << termcolor::reset << " quick" << std::endl;
        std::cout << "---other---" << std::endl;
        std::cout << termcolor::bright_magenta << "3)" << termcolor::reset << " help" << std::endl;
        std::cout << termcolor::bright_magenta << "0)" << termcolor::reset << " exit" << std::endl;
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

//apo dw kai pera arxizei to leetompourdelo 
std::string leet_a(const std::string& kword){ //leet A = 4
    std::string kword_tmp { kword };
    try{
        for(auto& c : kword_tmp){
            if(c == 'a') c = '4';
            else if(c == 'A') c = '4';
        }
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

std::string leet_e(const std::string& kword){ //leet E = 3
    std::string kword_tmp { kword };
    try{
        for(auto& c : kword_tmp){
            if(c == 'e') c = '3';
            else if(c == 'E') c = '3';
        }
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

std::string leet_i(const std::string& kword){ //leet I = 1
    std::string kword_tmp { kword };
    try{
        for(auto& c : kword_tmp){
            if(c == 'i') c = '1';
            else if(c == 'I') c = '1';
        }
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

std::string leet_o(const std::string& kword){ //leet O = 0
    std::string kword_tmp { kword };
    try{
        for(auto& c : kword_tmp){
            if(c == 'o') c = '0';
            else if(c == 'O') c = '0';
        }
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

std::string leet_s(const std::string& kword){ //leet S = 2
    std::string kword_tmp { kword };
    try{
        for(auto& c : kword_tmp){
            if(c == 's') c = '2';
            else if(c == 'S') c = '2';
        }
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

std::string leet_full(const std::string& kword){ //syndiasmos olwn ton parapanw
    std::string kword_tmp { kword };
    try{
        for(auto& c : kword_tmp){
            switch(c){
                case 'a': case 'A': c = '4'; break;
                case 'e': case 'E': c = '3'; break;
                case 'i': case 'I': c = '1'; break;
                case 'o': case 'O': c = '0'; break;
                case 's': case 'S': c = '2'; break;
                default: break;
            }
        }
    } catch (const std::exception& err){
        errorLog(1, nullstr);
        std::cerr << "" << err.what();
        std::exit(1);
    }
    return kword_tmp;
}

//---RANDOM CAPIT.---

// Επιστρέφει όλες τις παραλλαγές με συνεχόμενα γράμματα κεφαλαία
// (μήκος παραθύρου 1 έως len-1, sliding σε όλη τη λέξη)
std::vector<std::string> slidingCapsVariants(const std::string& kword){
    std::vector<std::string> variants;
    size_t n = kword.size();
    for(size_t len = 1; len < n; ++len){
        for(size_t start = 0; start + len <= n; ++start){
            std::string tmp = kword;
            for(size_t k = start; k < start + len; ++k){
                tmp[k] = static_cast<char>(std::toupper(static_cast<unsigned char>(tmp[k])));
            }
            variants.push_back(tmp);
        }
    }
    return variants;
}

// Εφαρμόζει την παραπάνω σε όλη τη λίστα και προσθέτει τα νέα entries
void applySlidingCaps(std::vector<std::string>& mainList){
    std::vector<std::string> additions;
    for(const auto& w : mainList){
        auto vs = slidingCapsVariants(w);
        additions.insert(additions.end(), vs.begin(), vs.end());
    }
    mainList.insert(mainList.end(), additions.begin(), additions.end());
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
    std::cout << termcolor::bright_magenta << "version 1.3" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(350));
    std::cout << termcolor::bright_red << "\n\t    LEGAL NOTICE    \n" << std::endl;
    std::cout << termcolor::bright_red << "this script is not meant to be used for illegal activities such as unauthorised password cracking" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(350));
    std::cout << termcolor::reset << "-----features-----" << std::endl;
    std::cout << termcolor::bright_magenta << "exhaustive" << termcolor::reset << std::endl;
    std::cout << "--- exhaustive wordlist with all features enabled, all possible password combinations" << std::endl;
    std::cout << termcolor::bright_red << "WARNING " << termcolor::reset << "exhaustive mode may create very " << termcolor::bright_red << "large" << termcolor::reset << " files!" << std::endl;    consoleLog(STATIC, "quick");
    std::cout << termcolor::bright_magenta << "quick" << termcolor::reset << std::endl;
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
