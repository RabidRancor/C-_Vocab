#ifndef FRONTEND_H
#define FRONTEND_H


#include <iostream>
#include "Dict.hpp"
#include <array>
#include <string_view>
#include <string>
#include <limits>
#include <type_traits>

//return true if std::cin successfully extracts, false otherwise
//made it inline cuz idk why not.  safety?
inline bool checkInput(std::istream& buffer){

    //evaluate implicit boolean status of the input buffer
    const bool successful = static_cast<bool>(buffer);

    if(!successful)
        buffer.clear();

    //flush buffer regardless
    buffer.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return successful;
}


//created this function because I found myself repeating input validation boilerplate a lot
template <typename T>
T askUserInput(std::string_view prompt, std::string_view warning){
    T output{};

    while(true){
        std::cout<<prompt;
        
        //want to be able to extract spaces from std::cin
        //regular >> operator does not

        //std::is_same<> checkes if two types are the same and returns boolean
        //we only want spaces to be considered for extraction to string

        //std::is_same is an entire struct, while std::is_same_v is a variable


        //need if constexpr so this is evaluated at compile time
        //idk why it just does
        //i believe it has something to do with C++ evaluating types at compile time while this if-statement is a runtime thing
        if constexpr (std::is_same_v<T, std::string>){

            //std::getline() is much cleaner than operator>> so doesnt need full validation function

            //if it successfully extracts string (with spaces)
            if(std::getline(std::cin, output))
                return output;

            //otherwise, turn off failure mode and restart
            std::cin.clear();


        //if we don't want to extract spaces and only want a single input
        } else{
            std::cin>>output;

            if(checkInput(std::cin))
                return output;
        }


        //if extraction wasn't perfect
        std::cout<<warning<<'\n';
    }
}



//using string_view literals so the type for std::array defaults to std::string_view via CTAD
//because by default the CTAD will convert the array to const char*
using namespace std::string_view_literals;



class DictUI
{
private:

    //title default initializes to "Untitled" and Dictionary object is empty
    Dict current{};


    static constexpr std::string_view titlePrompt {"Dictionary Utility"};
    static constexpr std::string_view exitMessage {"Closing Program"};


    static constexpr std::array menuChoices {
        "Set new title for dictionary"sv,          //1
        "Import data for dictionary"sv,            //2
        "Export data from dictionary"sv,           //3
        "Add word to dictionary"sv,                //4
        "Remove word from dictionary"sv,           //5
        "Add definition for word"sv,               //6
        "Remove definition from word"sv,           //7
        "Add example for word definition"sv,       //8
        "Remove example from word definition"sv    //9
    };

    static constexpr std::string_view invalid{"Invalid input. Try again."};

public:

    //------------------------ PROGRAM FUNCTIONS -----------------------------



    void setTitle(){
        std::string_view newDict{"New dictionary title: "};


        //have to provide the type in angle brackets since CTAD doesn't seem to work on function templates
        std::string title{askUserInput<std::string>(newDict, invalid)};

        std::cout<<'\n';
        current.setTitle(title);
        std::cout<<"Dictionary title set to \""<<title<<"\".\n";
        return;
    }


    //------------------------------------------------------------------------




    void listOptions(){
        for (std::size_t i{0}; i < std::size(menuChoices); ++i){
            std::cout<<(i+1)<<". "<<menuChoices[i]<<'\n';
        }
        std::cout<<'\n';
    }


    bool selectOption(){
        std::string_view selection{"Selection: "};

        int choice{askUserInput<int>(selection, invalid)};


        switch(choice)
        {
        case -1:
            return false;
        case 1:
            setTitle();
            break;
        
        case 2:

            break;

        case 3:

            break;
        
        }
        
        return true;
    }


    //runs the program
    void run(){
        std::cout<<titlePrompt<<'\n';
        while (true){
            listOptions();
            if( !selectOption() ){
                break;
            }
        }

        std::cout<<exitMessage<<'\n';
        return;
    }
};


#endif