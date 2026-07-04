/*
/
/     ▄▄▄·  ▄▄· ▄▄▄ .▄▄▌  ▪  .▄▄ · ▄▄▄▄▄.▄▄ · 
/    ▐█ ▀█ ▐█ ▌▪▀▄.▀·██•  ██ ▐█ ▀. •██  ▐█ ▀.  
/    ▄█▀▀█ ██ ▄▄▐▀▀▪▄██▪  ▐█·▄▀▀▀█▄ ▐█.▪▄▀▀▀█▄ 
/    ▐█ ▪▐▌▐███▌▐█▄▄▌▐█▌▐▌▐█▌▐█▄▪▐█ ▐█▌·▐█▄▪▐█ 
/     ▀  ▀ ·▀▀▀  ▀▀▀ .▀▀▀ ▀▀▀ ▀▀▀▀  ▀▀▀  ▀▀▀▀  
/          `\\^^^made by superfunk$$$$ 
/            feel free to edit, correct
/                and distribute
/
*/


#include <iostream>
#include <string>
#include <fstream>
//#include <stdexcept> //for cin exceotion
#include <vector> //for main listlea
#include "lib.h" //main lib by acenet
//#include "libs/termcolor.hpp"

//Errorlog types
//Non-Fatal 0
//Fatal 1*/

//git check

int main() {
    //-------Menu sector----------------------------------------------------------------------------
    /*menu for refrence:
    1) main wlist creator
    2 advanced version
    3) help message
    4) exit*/
    /*Menu and the animated logo is called by the getUserOpt func (found in lib.h>)*/
    menu(false);
    short uOpt = getUserOpt();//uOpt is the menu option the user chooses
    //help message under construction

    //main branch-------------------------------

    //Menu Option 1:
    do{ //main branch
        if(uOpt==1){
            bool main_loop_flag { true }; //flag controlling the main loop
            std::string main_tmp { nullstr };
            std::vector<std::string> mainList;
            std::cout << "\n";
            consoleLog(NON_STATIC, "\033[3mcontinuing to wordlist creator..\033[0m]");
            
            consoleLog(STATIC, "enter keywords.\n\033[1mavoid non alphabetic characters(@,&,$,etc) and dates\003 \n\033[1mpress <0> to stop adding.\033[0m");//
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

                        mainList.push_back(makeAllCaps(main_tmp)); //ads the word in all caps
                        mainList.push_back(addEx(makeAllCaps(main_tmp)));

                        mainList.push_back(makeReverse(main_tmp)); //reverses the word and adds it
                        mainList.push_back(addEx(makeReverse(main_tmp)));

                        mainList.push_back(makefirstletterCapital(main_tmp));
                        mainList.push_back(addEx(makefirstletterCapital(main_tmp)));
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
                consoleLog(STATIC, "keywords succsessfuly logged\nproceding to dates..");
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
                            /*temp = std::string::apipend(mainList[indx]);
                            temp = std::string::append(mainDate);*/
                            temp = mainList[indx];
                            temp = temp + mainDate;
                            mainList.push_back(temp);
                            temp = nullstr;
                        }
                        //add date at the start
                        for(int indx=0;indx<=currentlistsize;indx++) {
                            /*temp = std::string::append(mainDate);
                            temp = std::string::append(mainList[indx]);*/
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
            //---------------------Save2File Sector------------------------------------------------------------------
            consoleLog(STATIC, "wordlist successfully created!\nprocedeing to save it in a file...\n");
            consoleLog(STATIC, "set the .txt file\nset the name or type <0> to use the default (wordlist.txt)");
            std::string filename {};
            filename = checkFIlename_val();
            //bool filenameExists = checkifFileExists(filename);
            std::ofstream saveFile(filename, std::ios::app); //creates or oppens the file
            unsigned long currentlistsize = mainList.size();
            for(int indx=0;indx<=currentlistsize;indx++) {
                if(saveFile.is_open()){
                    saveFile << mainList[indx] << "\n";
                } else
                    std::cerr << "couldnt open file";
            }
        
            //Dev state-------------------------------
            /*for(const std::string& i : mainList){
                print_animated(i, 3);
                //std::cout << " ";
                std::cout << std::endl;
            }*/
            //----------End of menu option 1------------------
        } else if(uOpt == 2){
            helpSection();
        } else if(uOpt == 0){
            print_animated("\033[3mbye..\003[0m", 3);
        } else {
            consoleLog(0, "please select and option from the coresponding menu...");
        }
    } while (uOpt != 0);


    //----------------------------------------
    std::cout << std::endl; //clean the buffer
    return EXIT_SUCCESS;
}

