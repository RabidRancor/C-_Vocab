#ifndef DICT_H
#define DICT_H


#include <vector>
#include <iostream>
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

    struct Dict{
        std::string title{};
        std::vector<Word> words{};
    };
}



class Dict
{

private:
    using Example = Objects::Example;
    using Definition = Objects::Definition;
    using Word = Objects::Word;
    using Dictionary = Objects::Dict;

    Dictionary m_dict{};

    //quick access of the actual vectors

public:
    //right now we have no constructor since we wont have initial data to put in it



    //getters (return read-only data structures)
    const Dictionary& getDictionary() const { return m_dict; }     //dictionary
    const Word& getWord(std::size_t i_word) const { return m_dict.words[i_word]; }     //specified word
    const Definition& getDefinition(std::size_t i_word, std::size_t i_def) const { return m_dict.words[i_word].definitions[i_def]; }    //specified definition
    const Example& getExample(std::size_t i_word, std::size_t i_def, std::size_t i_ex) const { return m_dict.words[i_word].definitions[i_def].examples[i_ex]; }   //specified example



    bool wordExists(std::string_view wordString) const{
        for(const auto& word : m_dict.words){
            if (word.name == wordString)
                return true;
        }
        return false;
    }


    bool defExists(std::size_t i_word, std::string_view wordString) const{
        for(const auto& definition: m_dict.words[i_word].definitions){
            if (definition.description == wordString)
                return true;
        }
        return false;
    }

    bool exExists(std::size_t i_word, std::size_t i_def, std::string_view exString) const{
        for(const auto& example: m_dict.words[i_word].definitions[i_def].examples){
            if (example.text == exString)
                return true;
        }
        return false;
    }


    //for the sake of reducing boilerplate (and saving my sanity)
    //I'm gonna make getter functions to avoid nested dot operators

    //and because I suck, I'm gonna nest them

    //  second one calls the previous

    //  good luck remembering this a month from now

    //also i added aliases

    

    auto& words() { return m_dict.words; }
    Word& word(std::size_t i_word) { return words()[i_word]; }

    auto& definitions(std::size_t i_word) { return word(i_word).definitions; }
    Definition& definition(std::size_t i_word, std::size_t i_def) { return definitions(i_word)[i_def]; }

    auto& examples(std::size_t i_word, std::size_t i_def) { return definition(i_word, i_def).examples; }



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
    bool removeWord(std::size_t i_word){

        //if index is out of range (doesn't exist)
        if (i_word >= std::size( words() ))
            return false;

        //just part of the syntax for .erase()
        words().erase( 
            words().begin() + i_word 
        );

        return true;
    }


    //the overloaded getter functions let me essentially alias some nasty nested dot operator stuff
    //while maintaining indexing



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









    //next section is likely not needed





    //because the following 3 functions are const, we need to overload the non-const getters to allow for const versions
    //the earlier getters assume m_dict is non-const
    //so they cannot be used when getWordNames(), getDefDescriptions, etc... assume m_dict is const



    //when you pass it a const version of m_dict, it is considered a different function
    //recall that overload functions cannot be distinguished based on return type

    const auto& words() const { return m_dict.words; }
    const Word& word(std::size_t i_word) const { return words()[i_word]; }

    const auto& definitions(std::size_t i_word) const { return word(i_word).definitions; }
    const Definition& definition(std::size_t i_word, std::size_t i_def) const { return definitions(i_word)[i_def]; }

    const auto& examples(std::size_t i_word, std::size_t i_def) const { return definition(i_word, i_def).examples; }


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


    //function to turn an input string into an index
    //gonna use optional to invoke fail state
    std::optional<std::size_t> findWordIndex(std::string_view wordString) const{

        for (std::size_t i{0}; i < m_dict.words.size(); ++i){
            if (m_dict.words[i].name == wordString)
                return i;
        }

        return {};
    }


};



#endif