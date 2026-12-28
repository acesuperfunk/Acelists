/*
/
/     ▄▄▄·  ▄▄· ▄▄▄ .▄▄▌  ▪  .▄▄ · ▄▄▄▄▄.▄▄ · 
/    ▐█ ▀█ ▐█ ▌▪▀▄.▀·██•  ██ ▐█ ▀. •██  ▐█ ▀.  
/    ▄█▀▀█ ██ ▄▄▐▀▀▪▄██▪  ▐█·▄▀▀▀█▄ ▐█.▪▄▀▀▀█▄ 
/    ▐█ ▪▐▌▐███▌▐█▄▄▌▐█▌▐▌▐█▌▐█▄▪▐█ ▐█▌·▐█▄▪▐█ 
/     ▀  ▀ ·▀▀▀  ▀▀▀ .▀▀▀ ▀▀▀ ▀▀▀▀  ▀▀▀  ▀▀▀▀  
/                      v_1.3
/
/   ACELISTS is a command line password generator for linux.
/   using keywords it generates multiple possible passwords.
/   not intended to be used for unauthorised password cracking -^-
/
*/


#include <iostream>
#include <string>
#include <fstream>
#include <vector> 
#include <thread>
#include <chrono>
#include "../include/lib.h" 


int main() {
    /*Menu and the animated logo is called by the getUserOpt func (found in lib.h>)*/
    menu(false);
    short uOpt = getUserOpt();//uOpt is the menu option the user chooses

    while (uOpt == 3) { //help message
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); 
        helpSection(); 
        std::cout << std::endl;
        menu(true);     
        uOpt = getUserOpt(); 
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }    
    //main branch-------------------------------
    //Menu Option 1:
    if(uOpt==1){
        consoleLog(NON_STATIC, "exhaustive mode selected");
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        bool main_loop_flag { true }; //flag controlling the main loop
        std::string main_tmp { nullstr };
        std::vector<std::string> mainList;
        std::cout << "\n";
        //consoleLog(NON_STATIC, "\033[3m continuing to wordlist creator..\033[0m]");
        consoleLog(STATIC, "enter keywords.\n\033[1m avoid non alphabetic characters(@,&,$,etc) and dates\003[0m\n\033[1m press <0> to stop adding.\033[0m");//basic output for input
        //Main input loup
        try{
            do {
                consoleLog(USER_INPUT, nullstr);
                main_tmp = checkKeyword_inp(); // first check of keyword
                if(main_tmp == "0"){
                    main_loop_flag = false;
                }
                if(main_loop_flag){
                    /*!!!! After every function you see the function repeated inside addEx func.
                    This func (addEx) justs adds an <!>*/
                    mainList.push_back(main_tmp); //adds the original word to the list
                    mainList.push_back(addEx(main_tmp));

                    // !! All functions are explained in lib.h !!
                    mainList.push_back(makeAllCaps(main_tmp)); //ads the word in all caps //*
                    mainList.push_back(addEx(makeAllCaps(main_tmp)));

                    mainList.push_back(makeReverse(main_tmp)); //reverses the word and adds it //*
                    mainList.push_back(addEx(makeReverse(main_tmp)));

                    mainList.push_back(makefirstletterCapital(main_tmp));
                    mainList.push_back(addEx(makefirstletterCapital(main_tmp)));

                    //leet
                    mainList.push_back(leet_a(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_a(main_tmp)));
                    mainList.push_back(addEx(leet_a(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_a(main_tmp))));
                    
                    mainList.push_back(leet_e(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_e(main_tmp)));
                    mainList.push_back(addEx(leet_e(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_e(main_tmp))));

                    mainList.push_back(leet_i(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_i(main_tmp)));
                    mainList.push_back(addEx(leet_i(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_i(main_tmp))));
                    
                    mainList.push_back(leet_o(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_o(main_tmp)));
                    mainList.push_back(addEx(leet_o(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_o(main_tmp))));

                    mainList.push_back(leet_s(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_s(main_tmp)));
                    mainList.push_back(addEx(leet_s(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_s(main_tmp))));

                    mainList.push_back(leet_full(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_full(main_tmp)));
                    mainList.push_back(addEx(leet_full(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_full(main_tmp))));

                    //mainList.push_back(addNums1to9(main_tmp));
                    for(int i=0;i<=10;i++){
                        mainList.push_back(addNums1to9(main_tmp, i));
                        mainList.push_back(addNums1to9cont(main_tmp, i));
                        //
                        mainList.push_back(makeAllCaps(addNums1to9(main_tmp, i)));
                        mainList.push_back(makeAllCaps(addNums1to9cont(main_tmp, i)));
                        //
                        mainList.push_back(makeReverse(addNums1to9(main_tmp, i)));
                        mainList.push_back(makeReverse(addNums1to9cont(main_tmp, i)));
                        //
                        mainList.push_back(makefirstletterCapital(addNums1to9(main_tmp, i)));
                        mainList.push_back(makefirstletterCapital(addNums1to9cont(main_tmp, i)));
                    }
                    //random cap. without dates
                    applySlidingCaps(mainList);
                     //must be moved
                } else{
                    break;
                }
            } while(main_loop_flag == true);
            consoleLog(STATIC, "keywords succsessfuly logged!\n");
            consoleLog(NON_STATIC, "proceding to dates..");
        } catch(const std::exception& error_kword_loop){
            errorLog(1, nullstr);
            std::cerr << "kwords input error" << error_kword_loop.what();
        }
        //proceding to date input, same format
        try {
            bool date_loop_flag { true };
            std::string mainDate {};
            consoleLog(STATIC, "enter important dates\navoid non numerical symbols\npress <0> to stop adding.");
            do {
                consoleLog(USER_INPUT, nullstr);
                mainDate = checkDate_inp();
                if(mainDate == "0")
                    date_loop_flag = false;
                if(date_loop_flag){
                    mainList.push_back(mainDate);
                    mainList.push_back(makeReverse(mainDate));
                    long currentlistsize = mainList.size();
                    std::string temp { nullstr };
                    //add date on the end
                    for(int indx=0;indx<=currentlistsize;indx++){
                        temp = mainList[indx];
                        temp = temp + mainDate;
                        mainList.push_back(temp);
                        temp = nullstr;
                    }
                    //add date at the start
                    for(int indx=0;indx<=currentlistsize;indx++) {
                        temp = mainDate;
                        temp = temp + mainList[indx];
                        mainList.push_back(temp);
                        temp = nullstr;
                    }
                }
                applySlidingCaps(mainList);
            } while(date_loop_flag == true);
        } catch(const std::bad_exception& error_loop2){
            errorLog(1, "");
            std::cerr << "date input error" <<
            error_loop2.what();
        }
        //
        //---------------------Save2File Section------------------------------------------------------------------
        consoleLog(STATIC, "(^_^) wordlist successfully created!\nprocedeing to save it in a file...\n");
        consoleLog(STATIC, "set the .txt file\nset the name or type <0> to use the default (wordlist.txt)");
        std::string filename {};
        filename = checkFIlename_val();
        std::ofstream saveFile(filename, std::ios::app); //creates or oppens the file
        unsigned long currentlistsize = mainList.size();
        for(int indx=0;indx<=currentlistsize;indx++) {
            if(saveFile.is_open()){
                saveFile << mainList[indx] << "\n";
            } else
                std::cerr << "couldnt open file";
        }

    } else if (uOpt == 2){
        consoleLog(NON_STATIC, "quick mode selected");
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        bool main_loop_flag { true }; //flag controlling the main loop
        std::string main_tmp { nullstr };
        std::vector<std::string> mainList;
        std::cout << "\n";
        consoleLog(STATIC, "enter keywords.\n\033[1m avoid non alphabetic characters(@,&,$,etc) and dates\003[0m\n\033[1m press <0> to stop adding.\033[0m");//basic output for input
        //Main input loup
        try{
            do {
                consoleLog(USER_INPUT, nullstr);
                main_tmp = checkKeyword_inp(); // first check of keyword
                if(main_tmp == "0"){
                    main_loop_flag = false;
                }
                if(main_loop_flag){
                    mainList.push_back(main_tmp); //adds the original word to the list
                    mainList.push_back(addEx(main_tmp));

                    mainList.push_back(makefirstletterCapital(main_tmp));
                    mainList.push_back(addEx(makefirstletterCapital(main_tmp)));

                    //leet
                    mainList.push_back(leet_a(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_a(main_tmp)));
                    mainList.push_back(addEx(leet_a(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_a(main_tmp))));
                    
                    mainList.push_back(leet_e(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_e(main_tmp)));
                    mainList.push_back(addEx(leet_e(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_e(main_tmp))));
                    mainList.push_back(leet_i(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_i(main_tmp)));
                    mainList.push_back(addEx(leet_i(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_i(main_tmp))));
                    
                    mainList.push_back(leet_o(main_tmp));
                    mainList.push_back(makefirstletterCapital(leet_o(main_tmp)));
                    mainList.push_back(addEx(leet_o(main_tmp)));
                    mainList.push_back(addEx(makefirstletterCapital(leet_o(main_tmp))));

                    //mainList.push_back(addNums1to9(main_tmp));
                    for(int i=0;i<=10;i++){
                        mainList.push_back(addNums1to9(main_tmp, i));
                        mainList.push_back(addNums1to9cont(main_tmp, i));
                        //
                        mainList.push_back(makeAllCaps(addNums1to9(main_tmp, i)));
                        mainList.push_back(makeAllCaps(addNums1to9cont(main_tmp, i)));
                        //
                        mainList.push_back(makeReverse(addNums1to9(main_tmp, i)));
                        mainList.push_back(makeReverse(addNums1to9cont(main_tmp, i)));
                        //
                        mainList.push_back(makefirstletterCapital(addNums1to9(main_tmp, i)));
                        mainList.push_back(makefirstletterCapital(addNums1to9cont(main_tmp, i)));
                    } //must be moved
                } else{
                    break;
                }
            } while(main_loop_flag == true);
            consoleLog(STATIC, " (^_^) keywords succsessfuly logged\nproceding to dates..");
        } catch(const std::exception& error_kword_loop){
            errorLog(1, nullstr);
            std::cerr << "kwords input error" << error_kword_loop.what();
        }
        //proceding to date input, same format
        try {
            bool date_loop_flag { true };
            std::string mainDate {};
            consoleLog(STATIC, "enter important dates\navoid non numerical symbols\npress <0> to stop adding.");
            do {
                consoleLog(USER_INPUT, nullstr);
                mainDate = checkDate_inp();
                if(mainDate == "0")
                    date_loop_flag = false;
                if(date_loop_flag){
                    mainList.push_back(mainDate);
                    mainList.push_back(makeReverse(mainDate));
                    long currentlistsize = mainList.size();
                    std::string temp { nullstr };
                    //add date on the end
                    for(int indx=0;indx<=currentlistsize;indx++){
                        temp = mainList[indx];
                        temp = temp + mainDate;
                        mainList.push_back(temp);
                        temp = nullstr;
                    }
                    //add date at the start
                    for(int indx=0;indx<=currentlistsize;indx++) {
                        temp = mainDate;
                        temp = temp + mainList[indx];
                        mainList.push_back(temp);
                        temp = nullstr;
                    }
                }
            } while(date_loop_flag == true);
        } catch(const std::bad_exception& error_loop2){
            errorLog(1, "");
            std::cerr << "date input error" <<
            error_loop2.what();
        }
        //
        //---------------------Save2File Section------------------------------------------------------------------
        consoleLog(STATIC, "(^_^) wordlist successfully created!\nprocedeing to save it in a file...\n");
        consoleLog(STATIC, "set the .txt file\nset the name or type <0> to use the default (wordlist.txt)");
        std::string filename {};
        filename = checkFIlename_val();
        std::ofstream saveFile(filename, std::ios::app); //creates or oppens the file
        unsigned long currentlistsize = mainList.size();
        for(int indx=0;indx<=currentlistsize;indx++) {
            if(saveFile.is_open()){
                saveFile << mainList[indx] << "\n";
            } else
                std::cerr << "couldnt open file";
        }

    }
    else if(uOpt == 0){
        print_animated("\033[3m (0<>0) bye...\003", 55);
    } /*else {
        consoleLog(0, "(0_-) please select and option from the corresponding menu...");
    }*/
    
    //----------------------------------------
    std::cout << std::endl; //clean the buffer
    return EXIT_SUCCESS;
}

//----------------------------------------------------------EOF-----------------------------------------------------------