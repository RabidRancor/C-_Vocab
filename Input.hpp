#ifndef INPUT_CHECKS_H
#define INPUT_CHECKS_H

#include <iostream>
#include <limits>           //for  std::numeric_limits
#include <string>
#include <string_view>
#include <type_traits>      //for  std::is_same_v  and  std::is_integral_v
#include <utility>          //for  std::pair
#include <cassert>
#include <optional>



namespace Warnings
{
    constexpr std::string_view invalidInput{"Invalid input. Try again."};
    constexpr std::string_view outOfRange{"Index is out of range. Try again."};
    constexpr std::string_view backwardsRange{"Max must be at least min. Try again."};
}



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
//decided not to make the warning message customizable, because it's unnecessary and should be object-agnostic

//if user presses enter (empty), it exits the function

template <typename T>
T askUserInput(std::string_view prompt){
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
            if(std::getline(std::cin, output)){

                //if user enters valid input and it extracts properly
                return output;
            }

            //otherwise, turn off failure mode and restart
            std::cin.clear();


        //if we don't want to extract spaces and only want a single input
        } else{
            std::cin>>output;

            if(checkInput(std::cin))
                return output;
        }


        //if extraction wasn't perfect
        std::cout<<Warnings::invalidInput<<'\n';
    }
}




//since this will be used by a couple functions
//returns the min and max

//user must pass in the min and max indices of the container object

//supports negative indexing, since it's templated and not forced to use std::size_t

//offset allows for easy 1-indexing

//T = T{0} apparently avoids potential narrowing errors

template <typename T>
std::pair<T, T> askUserRange(std::string_view minPrompt, std::string_view maxPrompt, T min, T max, T offset = T{0})
{

    //even though I will be doing checks for this within the frontend,
    //it's good practice for me to add these assertions since I want this function to work with any container object
    
    //two things must not be true for this function to operate properly
    //  the indices must be integral type (int, unsigned int, std::size_t, etc...)          compile time assertion 
    //  the max must be at least the min                                                    runtime assertion (min and max are dynamic)

    static_assert(std::is_integral_v<T>, "Object bounds must be integral-type");
    assert(min <= max && "Object max must be at least object min");



    //for 1-indexing and other offsets
    const T visualMin{min+offset};
    const T visualMax{max+offset};


    T lower{};

    while (true){
        lower = askUserInput<T> (minPrompt);

        if (lower < visualMin || lower > visualMax){
            std::cout<<Warnings::outOfRange<<'\n';
            continue;
        }

        break;
    }

    T upper{};

    while(true){
        upper = askUserInput<T> (maxPrompt);

        if(upper < visualMin || upper > visualMax){
            std::cout<<Warnings::outOfRange<<'\n';
            continue;
        }

        if (upper < lower){
            std::cout<<Warnings::backwardsRange<<'\n';
            continue;
        }

        break;
    }

    //static-cast 
    return { lower-offset, upper-offset };
}

#endif