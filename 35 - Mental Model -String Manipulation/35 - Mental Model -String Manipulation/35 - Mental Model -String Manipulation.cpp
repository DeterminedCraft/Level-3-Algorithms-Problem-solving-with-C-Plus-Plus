#include <iostream>
#include <string>
#include <vector>
using namespace std;


/*
 ### 1: This is the BIGGEST PRE-REQUISITE to understanding the actual mental model which is section # 2 of this specific file
 ******************************************************************************************************************************
 Pre-requisite: Simply understand the following:

 Words in a text are splitted based on a space.

 For example:

 string text = "Ahmad E-Aina is studying programming at programming Advices."

 so based on the space we will split the words

 - The first word is stored into 'sWord' variable.
   then, we check that this word is not an empty space so we can process it (to be printed out or counted or added to a container, etc.).

 - The second word will be stored into the same sWord variable (overriding the first word/value).then we check that
   its value is not an empty space so that we can process it. etc. etc.

   and this process of storing each word into sWord variable and then IMMEDIATELY ensuring that its value is not
   an empty space so we cdould process it AS REQUIRED
   is a MANDATORY / FIXED/ COMMON step no matter what the problem is.


   Similarly,
   Words in a sentence can also be splitted based on, for example, a 3-letter substring or any other substring you need.
   WHERE ALL WHAT'S MENTIONED ABOVE APPLIES.

   *** This space or the 3-letter substring, for example, is called a "delimiter".

   so, one could have:

   string delimiter = " "; // Have ONE space only . We'll elaborate on why this is.

   or

   string delimiter = "ghy"  // or based on any other character(s) you choose to do the splitting.


   side note:  The String class contain the methods

   .substr(index, count of characters to take starting from & including the index)   // crucial to comprehend.
   .erase()
   .find()   // Example   .find("N")   // returns the index of the first N character it encounters.


  Examples:

  substring(2, 5)     // starting from index 2, take a substring of 5 characters.
  // = takes characters from index 2 (included) to index (2 + 5 - 1) = 6 (included)

  erase(13, 20)       // starting from index 13, erase 20 characters.
  // = erases characters from index 13 (included) to index (13 + 20 - 1) = 32 (included)


               A practical example:

               string name = "Ahmad El-Aina";  // one space between 2 words.

               // to print the first name only:
               cout << name.substr(0,5) << endl; // starting from index 0 where A is, take 5 characters starting from & including index 0,
                                                  // this will result in "Ahmad" printed out.
                                        // again according to the formula:
                                        // 5 here is the count of characters taken in the substring starting from index 0

                                        // separately speaking - 5 as an index, happens to be the index of the space.
                                        // SO THAT, the substring does NOT include it. But it does for the character before it.

               // However, the above line is considered hardcoding,
               // as the string value may change or come from an external source (database or user-input & what have you).

               // so make it dynamic:
               cout << name.substr(0, name.substr(name.find(" ")) << endl;

 ******************************************************************************************************************************

 Mental Model: The following code snippet is a FIXED INEVITABLE:

               Which is, again, to split each word based on the delimiter,
               store it into an sWord variable.
               Then, make sure its value is not an empty space so that it could be processed
               according to the what the problem dictates.


               string text = "This is Ahmad studying at Programming Advices";
               // or instead, have a reading function that reads the user input.

               string delimiter = " "; // HAS to be ONE space (investigate it, I doubt it). will explain this as we progress though.

               short pos = 0; // accompanies the delimiter.

               string sWord = ""; // accompanies the delimiter. // no space.


               Now the fun part. let's break it down into pieces and then combine them together:

               text.find(delimiter) // this method returns the index that the delimiter starts with

               // for example, if the delimter = " "       , then the index of the space is returned.
               //              if the delimeter = "abc"    , then the index that 'a' only occupied is returned.

               // Moreover - if the delimiter is NOT found, then a huge number is returned
               // such as
               // 18446744073709551615 which is,
    //some long ass random number since " " or "abc" does NOT exist in the string.
    // .And because it's too long, C++ saves it in a reserved variable called string::npos :

    //  text.find(delimiter) !=  std::string::npos
    //ensures that .find() function does NOT return some long ass number = delimiter exists as its index is found.


    // while(  ( pos = text.find(delimiter)   )  !=  std::string::npos)     // true as long as pos stores the index of the delimiter = delimter is found.
              🔼                             🔼
              🔼                             🔼 // these opening and closing brackets () are EXTREMLY IMPORTANT. Otherwise, error is rendered.

     Order of execution:
          1. text.find(delimiter)
          2. result assigned to pos
          3. pos compared against std::string::npos
          4. if comparison is true → execute loop body
          5. repeat.

          so if the while condition is true (index of the delimiter is found):

           // then in this case, take the substring of the first word ONLY:

            MANDATORY STEP---> string sWord = substr(0, pos)

            // Takes a substring starting from index 0 of length pos.
           // Equivalent to taking characters from index 0 up to (but not including) index pos.

            MANDATORY STEP---> if (sWord != "") // we do not want empty spaces stored in sWord.  Imaging having "Ahmad      El-Aina    from         advices"
                               {
                                // do the processing here. For example:

                               //      cout << sWord << endl;

                               // or:  count ++; // to start counting the words.   (after declaring short count)

                               // or:  vWords.push_back(sWord)                     (after declaring a vector)

                               }

            MANDATORY STEP--->      AFTER  1- storing the individual word in sWord.
                                           2- making sure its value is not an empty space so
                                              then, we can process this specific individual word.

                                    we ERASE, ALWAYS from 0,
                                    this word PLUS the entire delimiter that comes after it:

                                    erase(0, pos + delimiter.length()) n// ensures that the individual word is erased plus the delimiter that comes after.



             MANDATORY STEP--->    After keeping on erasing from the text/sentence/original string,
                                   we'll reach a stage where it only contains one last word that is
                                   natuarally/ normally not followed by a delimiter


                                   Then in this case, the while statement would return false as no delimiter is found.

                                   while( (pos = text.find(delimiter)) !=  std::string::npos)

                                   In order to process this last word ( no need to store it in sWord which is done via substring(0, pos))


                                   So outside the while statement have the following:


                                   if(text != "")
                                   {
                                     // simply process it here (print it out, count it, or add it to a container such as vector, etc.)

                                   }



 In Summary:

   Mental Model:

 1. Find the delimiter.
 2. Extract everything before it into sWord.
 3. Process sWord.
 4. Erase the processed portion plus the delimiter.
 5. Repeat until no delimiter exists.
 6. The remaining text is the final token; process it separately.

 The delimiter may be a space character, another character, or a string.

 This pattern remains the same whether we are:
 - Printing words
 - Counting words
 - Storing words in a vector
 - Replacing words
 - Searching for words

 Only the "processing step" changes.


*/


////Note: The above section # 1 is CRUCIAL to understand this actual mental model.

/*  ################################################################ 2: The Actual Mental Model ##########################################################

    Manipulating Strings is done either with: (depends on how you want to do the processing).

    - PrintEachWordInString()
    - CountWordsInString()
    - SplitString()  // to split a string into a vector by the way, and returns the vector initialized/filled with the strings splitted.
                    // it takes 2 arguments:   1-The string to manipulate.   2-The delimiter (what you split based on).

     Which is the opposite of:

    - JoingStrings() // to join strings existing in a vector by the way, and returns the combined string.
                    //  takes 2 arguments:   1- The vector ALREADY initialized with strings.  2- The delimiter.
                    
    // with each iteration we accumulate the element and the delimiter.




    -ReverseWordsInString()   // It takes a string argument.
    
      // Inside it, we'll have: 
      SplitString()   // again, splitting the words into a vector.

      then,
      - JoinStringsInReverse() // iterates through each & every element in the vector  but in reverse ( = using an iterator object)
                              // accumulating elements with the one space delimiter
                              // it returns a string
                             // lastly, you return the string.
    



   1- To Print the words in a text:      Then simply call the procedure:    PrintEachWordInString()  */

   //Inside MAIN() have:

int main()
{
    short MinLength = 1;
    short MaxLength = 1000;
    string sentence = ReadStringInRange("Please Enter Your String: \n", MinLength, MaxLength);

    //unless you want to hardcode the text or feed it into the code from somewhere else.

    PrintEachWordInString(sentence);

    return 0;

}


// Where the implementation is:

void PrintEachWordInString(string sentence) // Pass by value because the function modifies 'sentence' using erase() after processing it.
{
    string delimiter = " "; // declared inside the procedure as the name of the procedure implies that the delimiter can not be anything other
    // than a space. Therefore, there is no reason to pass the space delimiter as an argument to this procedure call (why complicate things ?)
    short pos = 0;
    string sWord = " ";

    while ((pos = sentence.find(delimiter)) != string::npos)
    {
        sWord = sentence.substr(0, pos);

        if (sWord != " ")
        {
            cout << sWord << endl;
        }

        sentence.erase(0, pos + delimiter.length());
    }

    if (sentence != " ")
    {
        cout << sentence << endl;
    }
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 2- To count the words in a text:       then, simply call the function  CountWordsInString()

// Inside MAIN() have:

int main()
{
    short MinLength = 1;
    short MaxLength = 1000;

    string sentence = ReadStringInRange("Please Enter Your String: \n", MinLength, MaxLength);
    // unless you want to hardcode the string or fed it to the code from somewhere else.

    CountWordsInString(sentence);  // and off course you need to capture the returned value in a variable.

}



// where the implementation is:
short CountWordsInString(string sentence) // Pass by value because the function modifies 'sentence' using erase() after processing it.
{
    short count = 0;

    string delimiter = " ";
    short pos = 0;

    string sWord = " ";

    while ((pos = sentence.find(delimiter)) != string::npos)
    {
        sWord = sentence.substr(0, pos);

        if (sWord != "")
        {
            count++;
        }

        sentence.erase(0, pos + delimiter.length());
    }

    if (sentence != "")
    {
        count++;
    }

    return count;
}



// THE MOST IMPORTANT OF THEM ALL:
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 3- To Push the words in a text into a vector, simply call the function  SplitString() 
// where the string is splitted based on a delimiter.
// This is why this funcction takes 2 arguments:  1- The string  2- The delimiter.

// this is also used when we need, for example, to print [but in reverse] the words in a text, 
// where you iterate in reverse over the words that have been pushed into the vector.
// 
// (where number 1 above is not used unless you want to modify it (and do not do it)).
// 
// OR if you simply want to save the words into a vector first as an intermediary step before printing them
// out even in order.

vector<string> SplitString(string sentence, const string& delimiter) // Pass by value because the function modifies 'sentence' using erase() after processing it.
{
    vector<string> vWords;

    short pos = 0;
    string sWord = "";

    while ((pos = sentence.find(delimiter)) != string::npos)
    {
        sWord = sentence.substr(0, pos);

        if (sWord != "")
        {
            vWords.push_back(sWord);
        }

        sentence.erase(0, pos + delimiter.length());
    }

    if (sentence != "")
    {
        vWords.push_back(sentence);
    }

    return  vWords;
}



void PrintElementsInVector(const vector<string>& vWords)
{
    for (const string& value : vWords)
    {
        cout << value << endl;
    }
}




int main()
{
    string sentence = "Mohammed Abu Hadhood @ProgrammingAdvices";  // unless you need user input or for the string to be fed to the code by a diff. mean.
    string delimiter = " ";

    vector <string> vWords = SplitString(sentence, delimiter);
    /*                    |
                          |------>   // to be included at the ebnd, after finishing typing the "return" keyword of the implementing function. */


                          // and then you can, for example, print out the elements inside the vector.
    PrintElementsInVector(vWords);

    return 0;
}





// 4- To join the strings ALREADY stored in a vector using a delimiter (a space, a comma and a space, a 3-letter substring, etc.).
//    Then, simply call the function    JoinStrings()

//Inside MAIN() have:

int main()
{
    string delimiter = " and ";  // results in      Mohammed and Ali and Fadi
    // string delimiter = " ";   // results in      Mohammed Ali Fadi
    // string delimiter = "###"; // results in      Mohammed###Ali###Fadi

    vector<string> vWords = { "Mohammed", "Ali", "Fadi" };

    string sentence = JoinStrings(vWords, delimiter);
    /*            |
                  |--->  // added at the very end, after finishing typing the "return" keyword of the implementing function. */
    return 0;
}

// where the implementation is:

string JoinStrings(const vector<string>& vWords, const string& delimiter)
{
    if (vWords.size() == 0)   // in case that the vector is empty (especially if the vector gets initialized dynamically from somewhere).
    {
        return "";
    }

    string SumSentence;  // what's returned   // akin to int sum = 0 for summing up 

    for (const string& word : vWords)
    {
        SumSentence += word + delimiter;  // WARNING: This will result in an extra delimiter being added after the last word.
        // We'll remove it in the return statement below.
//  SumSentence = SumSentence + word + delimiter;   // but the above line is better. 
    }

    return SumSentence.substr(0, SumSentence.length() - delimiter.length());
    // We subtract delimiter.length() so that the entire final delimiter is excluded.
    // Using -1 would only work if the delimiter were a single character.
    // This avoids hardcoding and works whether the delimiter is:
    // " ", ", ", "###", " and ", etc.
}

//////////////////////////////////////////////////////////////////////////////////////////////////



// ReverseWordsInString()   // It takes a string argument.

// Inside it, we'll have: 
//SplitString()   // again, splitting the words into a vector.

//then,
// JoinStringsInReverse() // iterates through each & every element in the vector  but in reverse ( = using an iterator object)
// accumulating elements with the one space delimiter
// it returns a string
// lastly, you return the string.


// Inside MAIN(), have: 

int main()
{
    short MinNumOfCharacters = 1;
    short MaxNumOfCharacters = 1000;
    string text = ReadStringInRange("Please Enter Your text: ", MinNumOfCharacters, MaxNumOfCharacters);


    string StringWithReversedWords = ReverseWordsInString(text);
    /*            |
                  |--->  // added at the very end, after finishing typing the "return" keyword of the implementing function. */
   

    return 0;
}

   // where the implementation is:
   


string ReverseWordsInString(const string& text)
{
    string delimiter = " ";

    vector<string> vWords = SplitStrings(text, delimiter);   // splitting strings of the text in a vector.
    /*                   |
                         |-->  // added at the end, after finishing typing the "return" keyword of the implementing function.*/
                         // The vector has now been initialized with individual words.


    return  JoinStringsInReverse(vWords, delimiter);

}




string JoinStringsInReverse(vector<string> vWords, const string& delimiter)  // vector pass by value as iterator will be used.
{
    string SumString;  // routine  // akin to int sum = 0    (plus same as stating string SumString = "" and will not store indeterminant (garbage) value as this is exclusive to numerical values.

    // we need to walk through the container (vector) in reverse.
    // an iterator object is preferred. 
    // it sits on the top of a vector structure:
    vector<string>::iterator iterator = vWords.end();

    while (iterator != vWords.begin())
    {
        iterator--;

        SumString = SumString + *iterator + delimiter;
    }

    // After the string (with the reversed words) is composed, 
    // it will have a delimiter attached to its end
    // so either trim it. But the best thing to do is to erase it, since the value of the delimiter could change to, for example, " and "

    return SumString.substr(0, SumString.length() - delimiter.length());  // better than just trimming.


}



















