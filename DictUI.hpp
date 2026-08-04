#ifndef FRONTEND_H
#define FRONTEND_H


#include <iostream>
#include "Dict.hpp"
#include "Input.hpp"
#include <array>
#include <string_view>
#include <string>




//using string_view literals so the type for std::array defaults to std::string_view via CTAD
//because by default the CTAD will convert the array to const char*
using namespace std::string_view_literals;



namespace UI
{
    constexpr std::string_view titleMessage {"Dictionary Utility"};
    constexpr std::string_view exitMessage {"Closing Program"};

    constexpr std::string_view begin{"Enter start index: "};
    constexpr std::string_view end{"Enter end index: "};



    constexpr std::array menuChoices {
        "Set new title for dictionary"sv,          //1
        "Import data for dictionary"sv,            //2
        "Export data from dictionary"sv,           //3
        "Show words"sv,                            //4
        "Show definitions for word"sv,             //5
        "Show examples for definition"sv,          //6
        "Add word to dictionary"sv,                //7
        "Remove word from dictionary"sv,           //8
        "Add definition for word"sv,               //9
        "Remove definition from word"sv,           //10
        "Add example for word definition"sv,       //11
        "Remove example from word definition"sv,   //12
        "Exit program"sv                           //0 
    };

}







class DictUI
{
private:

    //title default initializes to "Untitled" and Dictionary object is empty
    Dict current{};




public:

    //------------------------ PROGRAM FUNCTIONS -----------------------------


    //1
    void setTitle(){
        std::string_view prompt{"New dictionary title: "};

        //have to provide the type in angle brackets since CTAD doesn't seem to work on function templates
        std::string title{ askUserInput<std::string> (prompt)};

        current.setTitle(title);
        std::cout<<"Dictionary title set to \""<<title<<"\"\n";
    }


    //4
    void showWords(){

        //if there are no words, just tell the user it's empty
        if( current.empty() ){
            std::cout<<"Empty dictionary.\n";
            return;
        }

        std::cout<<"There are "<<current.size()<<" words\n";
        std::string_view rangePrompt{"0. Full List\n1. Range"};


        //ugly ternary operator

        //if the user inputs 1, then the user is prompted to type in a start and end index
        //  function askUserRange() returns a std::pair<std::size_t, std::size_t>

        //if the user inputs 0, then it sets the range to the indices of the entire dictionary
        const std::pair bounds{ 
                (askUserInput<bool> (rangePrompt))
                ? askUserRange( UI::begin, UI::end, current.start(), current.end() )
                : std::pair{current.start(), current.end()}
        };


        //this method allowed me to avoid repeating this for each condition
        for (std::size_t i{bounds.first}; i<=bounds.second; ++i){
            std::cout<<(i+1)<<". "<<current.getWord(i).name<<'\n';
        }

    }

    //------------------------------------------------------------------------




    void listOptions(){
        std::cout<<'\n';

        //print indices 0 to 11 (everything but the last string_view)
        for (std::size_t i{0}; i < (std::size(UI::menuChoices) -1); ++i ){
            std::cout<<(i+1)<<". "<<UI::menuChoices[i]<<'\n';
        }

        //neat little function for getting the last element of a container
        //not a fan of the hard-coded 0
        std::cout<<0<<". "<<UI::menuChoices.back()<<'\n';

        std::cout<<'\n';
    }


    bool selectOption(){
        std::string_view selection{"Selection: "};

        int choice{ askUserInput<int>(selection) };


        switch(choice)
        {
        case 0:
            return false;
        case 1:
            setTitle();
            break;
        
        case 2:

            break;

        case 3:

            break;
        case 4:
            showWords();
            break;
        }
        
        return true;
    }


    //runs the program
    void run(){
        std::cout<<UI::titleMessage<<'\n';
        while (true){
            listOptions();
            if( !selectOption() ){
                break;
            }
        }

        std::cout<<UI::exitMessage<<'\n';
        return;
    }
};


#endif