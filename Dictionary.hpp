#ifndef DICT_H
#define DICT_H


#include <vector>
#include <iostream>
#include <cassert>
#include <cctype>


namespace Objects{

    struct Example{
        std::string_view text{};
    };

    struct Definition{
        std::string_view desc{};
        std::vector<Example> examples{};
    };

    struct Word{
        std::string_view name{};
        std::vector<Definition> definitions{};
    };

    struct Dict{
        std::string_view title{};
        std::vector<Word> words{};
    };
}



class Dictionary
{

private:
    using Ex = Objects::Example;
    using Def = Objects::Definition;
    using Word = Objects::Word;
    using Dict = Objects::Dict;

    Dict m_dict{};

public:
    //right now we have no constructor since we wont have initial data to put in it



    //getters (return read-only data structures)
    const Dict& dictionary() const { return m_dict; }     //dictionary
    const Word& word(std::size_t i_word) const { return m_dict.words[i_word]; }     //specified word
    const Def& definition(std::size_t i_word, std::size_t i_def) const { return m_dict.words[i_word].definitions[i_def]; }    //specified definition
    const Ex& example(std::size_t i_word, std::size_t i_def, std::size_t i_ex) const { return m_dict.words[i_word].definitions[i_def].examples[i_ex]; }   //specified example


    //helper function for returning a vector of just the words
    std::vector<std::string_view> words(){

        std::vector<std::string_view> returnVector{};
        for (const auto& word: m_dict.words){
            returnVector.push_back(word.name);
        }
        return returnVector;
    }

    //helper function for returning a vector of just the definitions for a given word
    std::vector<std::string_view> definitions(std::size_t i_word){

        std::vector<std::string_view> returnVector{};
        for(const auto& def: m_dict.words[i_word].definitions){
            returnVector.push_back(def.desc);
        }
        return returnVector;
    }

    //helper function for returning vector of just the examples for a given definition
    std::vector<std::string_view> examples(std::size_t i_word, std::size_t i_def){
        std::vector<std::string_view> returnVector{};
        for(const auto& ex: m_dict.words[i_word].definitions[i_def].examples){
            returnVector.push_back(ex.text);
        }
    }

    //function to add new word to the dictionary
    void addWord(std::string_view word){

    }

};



//Basic UI and formatting

#endif