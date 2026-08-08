#ifndef DICT_H
#define DICT_H


#include <vector>
#include <string>
#include <string_view>
#include <cassert>
#include <optional>


namespace Objects{

    struct Example{
        std::string text{};
    };

    struct Definition{
        std::string description{};
        std::vector<Example> examples{};
    };

    struct Word{
        std::string name{};
        std::vector<Definition> definitions{};
    };

}



class Dict
{

private:
    using Example = Objects::Example;
    using Definition = Objects::Definition;
    using Word = Objects::Word;

    std::string m_title{};
    std::vector<Word> m_dict{};





    //for the sake of reducing boilerplate (and saving my sanity)
    //I'm gonna make helper functions to avoid nested dot operators
    //and because I am a masochist, I'm gonna nest them
    //   i.e. second one calls the previous

    //good luck remembering this a month from now

    //private because of weird const issues I was running into when trying to use in DictUI.hpp



    //read-only getters

    const auto& words() const { return m_dict; }
    const Word& word(std::size_t i_word) const { return words()[i_word]; }

    const auto& definitions(std::size_t i_word) const { return word(i_word).definitions; }
    const Definition& definition(std::size_t i_word, std::size_t i_def) const { return definitions(i_word)[i_def]; }

    const auto& examples(std::size_t i_word, std::size_t i_def) const { return definition(i_word, i_def).examples; }
    const Example& example(std::size_t i_word, std::size_t i_def, std::size_t i_ex) const { return examples(i_word, i_def)[i_ex]; }



    //writeable getters
    //overloads the previous getters for non-const

    auto& words() { return m_dict; }
    Word& word(std::size_t i_word) { return words()[i_word]; }

    auto& definitions(std::size_t i_word) { return word(i_word).definitions; }
    Definition& definition(std::size_t i_word, std::size_t i_def) { return definitions(i_word)[i_def]; }

    auto& examples(std::size_t i_word, std::size_t i_def) { return definition(i_word, i_def).examples; }





public:

    //right now, we just have a constructor to initialize the Dictionary with a name
    explicit Dict(std::string_view defaultTitle = "Untitled") 
        : m_title {defaultTitle}
    {}


    //access the member variable m_title
    const std::string& title() { return m_title; }





    //external getters that return read-only references to the objects
    //going to use these to read and iterate through the dictionary from the UI

    const Dict& getDictionary() const { return *this; }             //returns the current class instance

    const std::vector<Word>& getWords() const { return words(); }          //returns the vector of word objects

    const std::vector<Definition>& getDefinitions(std::size_t i_word) const { return definitions(i_word); }     //returns the vector of definition objects

    const std::vector<Example>& getExamples(std::size_t i_word, std::size_t i_def) const { return examples(i_word, i_def); }        //returns vector of example objects





    //for getting the actual text out of an object
    //war against boilerplate and repetition
    std::string_view wordString(std::size_t i_word) const { return word(i_word).name; }
    std::string_view defString(std::size_t i_word, std::size_t i_def) const { return definition(i_word, i_def).description; }
    std::string_view exString(std::size_t i_word, std::size_t i_def, std::size_t i_ex) const { return example(i_word, i_def, i_ex).text; }


    //just to make emptiness check easy, i added a dedicated helper function
    bool empty() const { return (std::size(m_dict) == 0); }


    //return number of words in the dictionary
    //equivalent to .size()
    std::size_t wordCount() const { 
        return std::size( m_dict ); }

    //return number of definitions for a word
    std::size_t defCount(std::size_t i_word) const {
        return std::size( definitions(i_word) );
    }

    //return number of examples for a given word and definition
    std::size_t exCount(std::size_t i_word, std::size_t i_def) const{
        return std::size( examples(i_word, i_def) );
    }


    //beginning and end indices of word list
    std::size_t firstWord() const { return 0; }
    std::size_t lastWord() const { return (wordCount() - 1); }             //might need to be upgraded later (if size is 0, this wont work)
    
    //beginning and end indices of definition list
    std::size_t firstDef() const {return 0;}
    std::size_t lastDef(std::size_t i_word) const { return defCount(i_word) - 1; }

    //beginning and end indices of example list
    std::size_t firstEx() const { return 0;}
    std::size_t lastEx(std::size_t i_word, std::size_t i_def) const { return exCount(i_word, i_def) - 1; }


    void setTitle(std::string_view title){
        m_title = title;
    }


    bool wordExists(std::string_view wordString) const{
        for(const auto& word : m_dict){
            if (word.name == wordString)
                return true;
        }
        return false;
    }


    bool defExists(std::size_t i_word, std::string_view wordString) const{
        for(const auto& definition: definitions(i_word)){
            if (definition.description == wordString)
                return true;
        }
        return false;
    }

    bool exExists(std::size_t i_word, std::size_t i_def, std::string_view exString) const{
        for(const auto& example: examples(i_word, i_def)){
            if (example.text == exString)
                return true;
        }
        return false;
    }
    



    //function to add new word to the dictionary
    //if word already exists, refuse to add it
    bool addWord(std::string_view text){

        //dont allow duplicate word names
        if(wordExists(text)){
            return false;
        }

        //recall, this is a std::vector of type Word, so we need to push a Word object
        //and initialize said Word object with the string
        //we can use aggregate initialization since it's a regular aggregate struct
        //the innermost curly brace initializes the string element of the struct
        words().push_back( 
            Word { std::string{ text }}
        );
        return true;
    }

    //function to remove word from dictionary
    //if input index is out of range (unsigned), don't
    bool removeWord(std::string_view text){

        //if it extracts properly to std::size_t
        //std::optional requires dereference
        if (auto i_word = findWordIndex(text)){
            words().erase(
                words().begin() + *i_word
            );
            
            return true;
        }

        return false;
    }


    //function to add new definition for given word
    bool addDef(std::size_t i_word, std::string_view text){

        //if index is out of range (doesn't exist) or definition already exists
        //short circuit with the range check
        if(i_word >= std::size( words() ) || defExists(i_word, text))
            return false;

        definitions(i_word).push_back(
             Definition { std::string{ text }}
        );
        return true;
    }

    //function to remove definition for given word
    bool removeDef(std::size_t i_word, std::size_t i_def){

        //if index of word or definition are out of range (don't exist)
        if (i_word >= std::size( words() ) || i_def >= std::size( definitions(i_word)))
            return false;

        definitions(i_word).erase( 
            definitions(i_word).begin() + i_def 
        );
        return true;
    }


    //function to add an example for a given definition for a given word
    bool addEx(std::size_t i_word, std::size_t i_def, std::string_view text){

        //if word or definition dont exist, or the example already exists
        //uses short circuiting to avoid errors
        if(i_word >= std::size( words() ) || i_def>=std::size( definitions (i_word)) || exExists(i_word, i_def, text)){
            return false;
        }

        examples(i_word, i_def).push_back( 
            Example { std::string{ text }}
        );
        return true;
    }

    //function to remove an example
    bool removeEx(std::size_t i_word, std::size_t i_def, std::size_t i_ex){

        //if any of the indexes are out of range (dont exist)
        if (i_word >= std::size( words() ) || i_def >= std::size( definitions(i_word)) || i_ex >= std::size( examples (i_word, i_def))){
            return false;
        }

        examples(i_word, i_def).erase(
            examples(i_word, i_def).begin() + i_ex 
        );
        return true;
    }




    //need these functions to allow the user to find objects based on string inputs



    //just refreshing myself on std::optional<>

    //if it finds the word, it returns the index
    //to assess this, you check the implicit bool conversion of an auto variable set equal to the return value of this function
    //if it is true, then you can extract that value and use it
    //otherwise, assume it failed and continue some loop or break or idk

    //if it can't, it returns
    std::optional<std::size_t> findWordIndex(std::string_view inputWord) const{

        for (std::size_t i{0}; i < wordCount(); ++i){
            if (wordString(i) == inputWord)
                return i;
        }

        return {};
    }


    //returns the index of a desired definition based on string input
    std::optional<std::size_t> findDefIndex(std::size_t i_word, std::string_view inputDef) const{

        //check for out of range indices
        //unsigned so only one inequality needed
        if (i_word >= wordCount())
            return {};


        for (std::size_t i{0}; i< defCount(i_word); ++i){
            if(defString(i_word, i) == inputDef)
                return i;
        }

        return {};
    }


    std::optional<std::size_t> findExIndex(std::size_t i_word, std::size_t i_def, std::string_view inputEx) const{
        
        if (i_word >= wordCount() || i_def >= defCount(i_word))
            return {};

        
        for (std::size_t i{0}; i<exCount(i_word, i_def); ++i){
            if(exString(i_word, i_def, i) == inputEx)
                return i;
        }

        return {};
    }





#ifdef extras

    //next section is likely not needed


    //because the following 3 functions are const, we need to overload the non-const getters to allow for const versions
    //the earlier getters assume m_dict is non-const
    //so they cannot be used when getWordNames(), getDefDescriptions, etc... assume m_dict is const



    //when you pass it a const version of m_dict, it is considered a different function
    //recall that overload functions cannot be distinguished based on return type
    //treating the member variables as const is enough to make it an overload



public:

    //helper function for returning a vector of just the words
    std::vector<std::string_view> getWordNames() const{

        std::vector<std::string_view> returnVector{};
        for ( const auto& word: words() ){
            returnVector.push_back(word.name);
        }
        return returnVector;
    }

    //helper function for returning a vector of just the definitions for a given word
    std::vector<std::string_view> getDefDescriptions(std::size_t i_word) const{

        std::vector<std::string_view> returnVector{};
        for( const auto& def: definitions(i_word) ){
            returnVector.push_back(def.description);
        }
        return returnVector;
    }

    //helper function for returning vector of just the examples for a given definition
    std::vector<std::string_view> getExTexts(std::size_t i_word, std::size_t i_def) const{

        std::vector<std::string_view> returnVector{};
        for( const auto& ex: examples(i_word, i_def) ){
            returnVector.push_back(ex.text);
        }
        return returnVector;
    }



#endif

};



#endif