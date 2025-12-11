#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string> 

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        unsigned long long w[5] = {0, 0, 0, 0, 0};
        int group = 4;
        int position = 0;
        unsigned long long base = 1;

        for (int i = static_cast<int>(k.size()) - 1; i >= 0 && group >= 0; --i){
          HASH_INDEX_T num = letterDigitToNumber(k[i]);

          w[group] += num * base;

          base *= 36; 
          position++;

          if(position == 6){
            --group;
            position = 0;
            base = 1;
          }  
        }
       

       //assign rValues
       unsigned long long value = 0;

       for(int i = 0; i < 5; ++i){
        value += (unsigned long long)rValues[i] * w[i];
       }
       return (HASH_INDEX_T)value;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        
        //lower case 
        if (letter >= 'A' && letter <= 'Z'){
          letter = letter - 'A' + 'a';
        }

        //assign num 2 letter
        if (letter >= 'a' && letter <= 'z'){
          return static_cast<HASH_INDEX_T>(letter - 'a');
        }

        //assign num 2 num
        else if (letter >= '0' && letter <= '9'){
          return static_cast<HASH_INDEX_T>(26 + (letter - '0'));
        }
      return 0;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
