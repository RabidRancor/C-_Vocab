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

    constexpr std::string_view whichWord{"Which word does it belong to? "};
    constexpr std::string_view whichDef{"Which definition does it belong to? "};

    constexpr std::string_view missingWord{"Word not in dictionary. Try again."};
    constexpr std::string_view missingDef{"Word has no definitions."};
    constexpr std::string_view emptyDict{"Dictionary has no words."};


    constexpr std::array menuChoices {
        "Set new title for dictionary"sv,          //1

        "Add word to dictionary"sv,                //2
        "Add definition for word"sv,               //3
        "Add example for word definition"sv,       //4

        "Remove word from dictionary"sv,           //5
        "Remove definition from word"sv,           //6
        "Remove example from word definition"sv,   //7

        "Show metadata"sv,                         //8
        "Show word list"sv,                        //9
        "Search for word"sv,                       //10

        "Import data for dictionary"sv,            //11
        "Export data from dictionary"sv,           //12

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

    //offset for 1-indexing and the like
    void printWord(std::size_t i_word, std::size_t offset = 0, bool wordNum = true, bool defNum = true, bool exNum = true){
        //this function does not need to know if the word exists, because IT'S JUST AN INDEX
        //i took way too long to realize this


        //word name
        std::cout<<'\n';

        if (wordNum)
            std::cout<<'#'<<i_word+offset<<": ";

        std::cout<<current.wordString(i_word)<<": \n";


        //just declaring it since I use it more than once
        //why not
        std::size_t defCount = current.defCount(i_word);


        //if there are no definitions
        //I'm gonna check this first because it means you can skip example printing
        if (defCount == 0){
            std::cout<<"No definitions or examples\n";
            return;
        }

        for (std::size_t i_def{0}; i_def<defCount; ++i_def){

            std::cout<<'\t';

            //if user wants to print the definitions without numbers
            if (defNum)
                std::cout<<'('<<i_def+offset<<") ";

            std::cout<<current.defString(i_word, i_def)<<'\n';

            std::size_t exCount = current.exCount(i_word, i_def);
            //don't print if it has no examples
            if (exCount > 0){

                //can print examples without numbers
                for (std::size_t i_ex{0}; i_ex<exCount; ++i_ex){

                    std::cout<<"\t\t";

                    if (exNum)
                        std::cout<<i_ex+offset<<": ";


                    std::cout<<current.exString(i_word, i_def, i_ex)<<'\n';
                }

            }

        }
    }



    //continually prompts for a word and turns this into an index
    //since findWordIndex is std::optional, we have to check if its a null object or not
    //and if not, we dereference it
    std::size_t askForWord(std::string_view prompt, std::string_view warning){
        while (true){
            std::string inputWord{askUserInput<std::string> (prompt)};

            //early return
            if (const auto searchWord = current.findWordIndex(inputWord))
                return *searchWord;

            std::cout<<warning<<'\n';
        }
    }

    //continually prompts for a definition to turn into an index
    //takes in an int, rather than a std::string_view
    //because searching a long definition by string sounds taxing on the user
    //and unintuitive
    std::size_t askForDef(std::size_t i_word, std::string_view prompt, std::size_t offset = 0){

        while (true){
            std::size_t i_def {askUserInput<std::size_t> (prompt)};

            //if the n-offset index is >= the largest index + offset, then it is out of range
            //recall, std::size_t is unsigned, so 0+offset is the minimum allowable index
            //so it has to fall between these two inequalities

            if (i_def < offset || i_def > (current.lastDef(i_word) + offset) ){
                std::cout<<Warnings::outOfRange<<'\n';
                continue;
            }

            return i_def-offset;
        }
    }


    bool checkDictEmpty(){
        if (current.empty()){
            std::cout<<UI::emptyDict<<'\n';
            return true;
        }

        return false;
    }

    bool checkWordEmpty(std::size_t i_word){
        if (current.defCount(i_word) == 0){
            std::cout<<UI::missingDef<<'\n';
            return true;
        }

        return false;
    }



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


    //2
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

    
    //3
    void addDef(){

        if (checkDictEmpty()){
            return;
        }

        //created function askForWord to avoid the visual cancer of nested while loops
        std::size_t i_word{ askForWord(UI::whichWord, UI::missingWord) };
        std::string_view inputWord{current.wordString(i_word)};

        printWord(i_word, 1, false, false, false);
        std::cout<<'\n';

        constexpr std::string_view prompt2{"New definition: "};
        std::string inputDef{askUserInput<std::string> (prompt2)};

        //.addDef() returns false if index is out of range or duplicate exists
        if (current.addDef(i_word, inputDef))
            std::cout<<"New definition added for "<<quote(inputWord)<<'\n';
        else{
            std::cout<<"Duplicate definition\n";
        }
    }


    //4
    void addEx(){

        if (checkDictEmpty()){
            return;
        }

        std::size_t i_word{ askForWord(UI::whichWord, UI::missingWord) };
        std::string_view inputWord{current.wordString(i_word)};


        printWord(i_word, 1, false, true, false);

        if (current.defCount(i_word) == 0){
            std::cout<<"\nCan't add example without definitions\n";
            return;
        }


        //get definition with index, not string
        //need a function for showing definitions in enumerated list
        //separate from askUserRange
        std::size_t i_def{ askForDef(i_word, UI::whichDef, 1) };


        constexpr std::string_view prompt{"New example: "};

            while (true){
                std::string inputEx{askUserInput<std::string> (prompt)};

                //if example is a duplicate
                if (current.exExists(i_word, i_def, inputEx)){
                    std::cout<<"Duplicate example. Try again.\n";
                    continue;
                }

                else{
                    current.addEx(i_word, i_def, inputEx);
                    std::cout<<"New example added\n";
                    return;
                }
            }
    }


    //5
    void removeWord(){
        if (checkDictEmpty()){
            return;
        }
        
        constexpr std::string_view prompt{"Word to remove: "};

        //has to be std::string or data gets corrupted
        std::string inputWord{ askUserInput<std::string> (prompt) };

        if (current.removeWord(inputWord)){
            std::cout<<quote(inputWord)<<" removed from the dictionary\n";
            return;
        }
        else{
            std::cout<<UI::missingWord<<'\n';
        }

    }


    //6
    void removeDef(){
        if (checkDictEmpty()){
            return;
        }

        std::size_t i_word{askForWord(UI::whichWord, UI::missingWord)};

        //no definitions, don't bother
        if (checkWordEmpty(i_word)){
            return;
        }

        printWord(i_word, 1, false, true, false);
        std::cout<<'\n';

        constexpr std::string_view prompt{"Which definition to delete? "};
        std::size_t i_def{askForDef(i_word, prompt, 1)};

        current.removeDef(i_word, i_def);
        std::cout<<"Definition removed from word.\n";
    }


    //7
    void removeEx(){
        if (checkDictEmpty()){
            return;
        }
    }



    //8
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


    //9
    void showWords(){

        if (checkDictEmpty()){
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
        std::pair<std::size_t, std::size_t> bounds { current.firstWord(), current.lastWord()};

        //if user chooses 1, then ask for a range
        if (askUserInput<bool> (rangePrompt)) 
        {
            //since we are adding 1 to the indices, it needs to be compared against the bounds + 1
            //since it needs to know if:
            //      inputted min is at least the vector min + 1
            //      inputed max is at moost the vector max + 1


            //had to cast it to std::size_t because it was treating 1 as int
            bounds = askUserRange( UI::begin, UI::end, current.firstWord(), current.lastWord(), std::size_t{1});

            //converts back to 0-indexing so we can use the below for loop (which assumes 0 indexing)

        }

        std::cout<<'\n';

        //this way allowed me to avoid repeating this for each condition
        for (std::size_t i{bounds.first}; i<=bounds.second; ++i){
            std::cout<<'#'<<(i+1)<<": "<<current.wordString(i)<<'\n';
        }
    }



    //10
    void searchWord(){
        if (checkDictEmpty()){
            return;
        }

        std::size_t i_word{ askForWord("Word: ", UI::missingWord)};
        printWord(i_word, 1, true, true, true);
    }



    //------------------------------------------------------------------------




    void listOptions(){
        std::cout<<"\nENTER NUMBER TO MAKE SELECTION\n";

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
        case 3:
            addDef();
            break;
        case 4:
            addEx();
            break;
        case 5:
            removeWord();
            break;
        case 6:
            removeDef();
            break;
        case 7:
            removeEx();
            break;
        case 8:
            metadata();
            break;
        case 9:
            showWords();
            break;
        case 10:
            searchWord();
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