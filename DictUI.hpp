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

        "Add word to dictionary"sv,                //2
        "Add definition for word"sv,               //3
        "Add example for word definition"sv,       //4

        "Remove word from dictionary"sv,           //5
        "Remove definition from word"sv,           //6
        "Remove example from word definition"sv,   //7

        "Show metadata"sv,                         //8
        "Show words"sv,                            //9
        "Show definitions for word"sv,             //10
        "Show examples for definition"sv,          //11

        "Import data for dictionary"sv,            //12
        "Export data from dictionary"sv,           //13

        "Exit program"sv                           //0 
    };

}


//little function to avoid boilerplate of having to concatenate quotation marks
std::string quote(std::string_view text){
    return ("\"" + std::string{text} + "\"");
}






class DictUI
{
private:

    //title default initializes to "Untitled" and Dictionary object is empty
    Dict current{};




public:

    //------------------------ PROGRAM FUNCTIONS -----------------------------


    //1
    void changeTitle(){
        constexpr std::string_view prompt{"Enter new dictionary title: "};

        //has to be std::string
        //when it was std::string_view, it spit out garbage
        std::string title{ askUserInput<std::string> (prompt) };

        current.setTitle(title);
        std::cout<<"Dictionary title set to "<<quote(title)<<'\n';
    }


    //4
    void metadata(){
        std::size_t numWords{current.wordCount()};
        std::size_t numDef{0};
        std::size_t numEx{0};

        //I designed helper functions for this, but they weren't really needed for this task
        //for each word in the std::vector of Word objects
        for (const auto& word : current.getWords()){
            
            //.definitions refers to the field in struct Word, not to the private helper function definitions()
            numDef += std::size(word.definitions);

            //for each definition in the std::vector of Dictionary objects
            for (const auto& def: word.definitions)

                //get the amount of elements in the std::vector holding the examples for a given definition
                numEx += std::size(def.examples);
        }

        std::cout<<"Title: "<<current.title()<<'\n';
        std::cout<<"Words: "<<numWords<<'\n';
        std::cout<<"Definitions: "<<numDef<<'\n';
        std::cout<<"Examples: "<<numEx<<'\n';

    }


    //5
    void showWords(){

        //if there are no words, just tell the user it's empty
        if( current.empty() ){
            std::cout<<"Empty dictionary\n";
            return;
        }


        //made this a variable solely for the sake of the ternary operator
        std::size_t dictSize{current.wordCount()};

        std::cout<<"Dictionary contains "<<dictSize<<" word"<<( (dictSize > 1) ? "s" : "")<<'\n';
        
        constexpr std::string_view rangePrompt{"Which words do you want to view (0 -> Full List, 1 -> Range): "};



        //if the user inputs 1, then the user is prompted to type in a start and end index
        //  function askUserRange() returns a std::pair<std::size_t, std::size_t>

        //if the user inputs 0, then it sets the range to the indices of the entire dictionary
        //because the UI uses 1-indexing, we need to offset the indices by 1

        //default the bounds to the min and max of the wordList
        std::pair<std::size_t, std::size_t> bounds { current.start(), current.end()};

        //if user chooses 1, then ask for a range
        if (askUserInput<bool> (rangePrompt)) 
        {
            //since we are adding 1 to the indices, it needs to be compared against the bounds + 1
            //since it needs to know if:
            //      inputted min is at least the vector min + 1
            //      inputed max is at moost the vector max + 1
            bounds = askUserRange( UI::begin, UI::end, current.start()+1, current.end()+1 );

            //converts back to 0-indexing so we can use the below for loop (which assumes 0 indexing)
            --bounds.first;
            --bounds.second;
        }

        std::cout<<'\n';

        //this way allowed me to avoid repeating this for each condition
        for (std::size_t i{bounds.first}; i<=bounds.second; ++i){
            std::cout<<(i+1)<<". "<<current.wordString(i)<<'\n';
        }
    }


    //8
    void addWord(){
        constexpr std::string_view prompt{"New word: "};

        //has to be std::string or data gets corrupted
        std::string newWord{ askUserInput<std::string> (prompt) };

        //.addWord() only returns true if it's a unique word and has been successfully added
        if(current.addWord(newWord)){
            std::cout<<quote(newWord)<<" added to dictionary\n";
            return;
        }

        std::cout<<'\"'<<newWord<<"\" is already in the dictionary\n";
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
        constexpr std::string_view selection{"Selection: "};

        int choice{ askUserInput<int>(selection) };

        std::cout<<'\n';
        switch(choice)
        {
        case 0:
            return false;
        case 1:
            changeTitle();
            break;
        case 2:
            addWord();
            break;
        case 8:
            metadata();
            break;
        case 9:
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