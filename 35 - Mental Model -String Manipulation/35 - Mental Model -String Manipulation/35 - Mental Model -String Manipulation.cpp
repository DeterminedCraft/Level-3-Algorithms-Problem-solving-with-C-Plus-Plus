#include <iostream>
#include <string>  
#include <vector>  // inevitable for using vectors.
using namespace std;


/*

 ### 1: This is the BIGGEST PRE-REQUISITE to understanding the actual mental model which is section # 2 of this specific file
 ******************************************************************************************************************************
    

 Words in a sentence are typically separated by spaces, where the space acts as a delimiter.

 For example:    "Ahmad El-Aina is studying programming"

 can be split into individual words by using:    string Delimiter = " ";

 The general idea is that each extracted word is temporarily stored in variable such as: sWord

 so that it can be processed according to the problem's requirements,
 for example:

    - Printing it.
    - Counting it.
    - Adding it to a vector.
    - Modifying it.

 The splitting process begins by searching for the delimiter using: Text.find(Delimiter)

 If the delimiter is found, we extract everything from index 0 up to
 (but not including) the delimiter and store it in sWord.

 Once sWord contains the extracted word, we process it.

 After processing the word, we erase from the original string:

    Word + Delimiter

 This shortens the original string and exposes the next word at the
 beginning of the string.

 The same process is then repeated:

    Find delimiter
            ↓
    Extract word into sWord
            ↓
    Process sWord
            ↓
    Erase word + delimiter
            ↓
          Repeat

 Notice that during each iteration, the newly extracted word is stored
 in the same sWord variable, replacing the previous word.

 EVENTUALLY, REPEATED ERASING leaves only one final word in the string.

 Normally, the final word is not followed by a delimiter. Therefore,
 Text.find(Delimiter) can no longer find a delimiter and returns:

    string::npos

 which causes the while loop to terminate.

 Since the final word never enters the loop body, it must be processed
 separately after the loop finishes by directly processing the remaining
 contents of the string.

 ======================================================================================================================
                           ALL OF THIS IS MANDATORY / FIXED no matter what the problem is.
 ======================================================================================================================



 /*
 Similarly, a string does not have to be split using a space.

 It can be split using any character or sequence of characters.

 Examples:

    string Delimiter = " ";      // Split by spaces.

    string Delimiter = ",";      // Split by commas.

    string Delimiter = "ghy";    // Split by a 3-character substring.

 The space, character, or substring used to divide the text is called a delimiter.

 Regardless of whether the delimiter consists of:

    - One character      (" ")
    - Multiple characters ("ghy")
    - Any other substring

 the exact same logic applies:

    Find delimiter
            ↓
    Extract everything before it
            ↓
    Store in sWord
            ↓
    Process sWord
            ↓
    Erase sWord + Delimiter
            ↓
    Repeat

 The only thing that changes is the value stored in the Delimiter variable.
 The splitting algorithm itself remains exactly the same.

*/

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
  

/* Side Note : The String class contain the methods

 .substr(Index, CountOfCharactersToTakeStartingFromAndIncludingTheIndex)   // Crucial to comprehend.

 .erase()

 .find()

 // Example:

 .find("N")
 // Returns the index of the first N character it encounters.



 // Examples:

 substr(2, 5)  
 // Starting from index 2, take a substring of 5 characters.

 // = takes characters from index 2 (included)
 //   to index (2 + 5 - 1) = 6 (included)



 erase(13, 20)
 // Starting from index 13, erase 20 characters.

 // = erases characters from index 13 (included)
 //   to index (13 + 20 - 1) = 32 (included)



// A practical example:

 string Name = "Ahmad El-Aina"; // One space between the two words.

 // To print the first name only:

 cout << Name.substr(0, 5) << endl;

// Starting from index 0 where A is,
// take 5 characters starting from and including index 0.


// This will result in:

 Ahmad

// being printed out.

// Again, according to the formula:

// 5 here is the count of characters taken in the substring
// starting from index 0.

// Separately speaking, 5 as an index happens to be the index
// of the space.

// So that the substring does NOT include it,
// but it DOES include the character before it.



// However, the above line is considered hardcoding,

// as the string value may change or come from an external source
// (database or user-input & what have you).



// So make it dynamic:

cout << Name.substr(0, Name.find(" ")) << endl;
*/

//////////////////////////////////////////////////TO PUT THINGS TOGETHER////////////////////////////////////////////
 /////////////////////////////////////////// THESE ARE THE CORE LINES OF CODE BELONGING TO MANY UTILITIES/////////////////////////////////////////////

string Text = "This is Ahmad studying at Programming Advices";  // or instead, have a reading function that reads the user input.

string Delimiter = " ";   // we chose one space as the delimiter.
short Pos = 0;   // goes hand in hand with the delimiter
string sWord = "";   // goes hand in hand with the delimiter     // never a " " (Explained in NOTE GAMMA at the every end if this mental model file).

while ((Pos = Text.find(Delimiter)) != std::string::npos)
{
    sWord = Text.substr(0, Pos); // takes a substring that's the word itself ONLY.

    if (sWord != "")  // never a " " (Explained in NOTE GAMMA at the every end if this mental model file).
    {
        // Process the word: for example, to print it out, to push it into a vector, to count the total number of words
   
        // cout << sWord << endl;      // Printing each word.
        //  // vWords.push_back(sWord);  // pushing each word.
        // count++;                   //  Counting the number of words.
    }

    Text.erase(0, Pos + Delimiter.length());   
    // Mutating (modifying) method; directly modifies the original string rather than returning information about it.
}

if (Text != "")   // never a " " (Explained in NOTE GAMMA at the every end if this Mental Model file).
{
    // Process the last word.

    // cout << Text << endl;      // Printing the last word.
    // count++;                   //  Counting the number of words.
    // vWords.push_back(Text);  // pushing each word.
}




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Further explanation:

//Regarding:
   string Delimiter = " ";   
   // the delimiter here is one empty space. Another delimiter could have two empty spaces "  " which is different off course.
           
   // Now the fun part. let's break it down into pieces and then combine them together:
    text.find(delimiter); // returns the index where the delimiter begins.

               // for example, if the delimter = " "       , then the index of the space is returned.
               //              if the delimeter = "abc"    , then the index that 'a' only occupied is returned.

// Moreover - if the delimiter is NOT found, then a huge number is returned
// such as
// 18446744073709551615 which is,
// 
    //some long ass random integer number (representing NOT FOUND) since " " or "abc" does NOT exist in the string.
    // .And because it's too long, C++ saves it in a reserved variable called string::npos :

    //  text.find(delimiter) !=  std::string::npos
    //ensures that, it only evaluates to true 
    // when.find() function does NOT return some long ass number = delimiter exists as its index is found.


       while(  ( pos = text.find(delimiter)   )   !=  std::string::npos)     // true as long as pos stores the index of the delimiter = delimter is found.
              🔼                             🔼
              🔼                             🔼 // these opening and closing brackets () are EXTREMLY IMPORTANT. Otherwise, error is rendered.
/*
     Order of execution:
          1. text.find(delimiter)
          2. result assigned to pos
          3. pos compared against std::string::npos
          4. if comparison is true → execute loop body
          5. repeat.

          so if the while condition is true (index of the delimiter is found):

           // then in this case, take the substring of the first word ONLY:

            MANDATORY STEP---> */ string sWord = substr(0, pos)

            // Takes a substring starting from index 0 of length pos.
           // Equivalent to taking characters from index 0 up to (but not including) index pos.
           
            /*  Example & Evidence :

              Text = "Ahmad El-Aina";
              Pos = 5;   // index of the space

              then, sWord = Text.substr(0, 5); // stores "Ahmad"      */


            MANDATORY STEP---> if (sWord != "") // // never a " " (Explained in NOTE GAMMA at the every end if this mental model file). Verify the following:we do not want empty spaces stored in sWord.  Imaging having "Ahmad      El-Aina    from         advices"
                               {
                                // do the processing here. For example:

                               //      cout << sWord << endl;

                               // or:  count ++; // to start counting the words.   (after declaring short count)

                               // or:  vWords.push_back(sWord)                     (after declaring a vector)

                               }

            MANDATORY STEP---> /*    AFTER  1 - storing the individual word in sWord.
                                            2- making sure its value is not an empty space so
                                               then, we can
                                            3- process this specific individual word.

                                    WE ERASE, ALWAYS from 0,
                                    this word PLUS the entire delimiter that comes after it:  */ 

                                    erase(0, pos + delimiter.length()) n// ensures that the individual word is erased plus the delimiter that comes after.



             MANDATORY STEP---> /*  After keeping on erasing from the text/sentence/original string,
                                   we'll reach a stage where it only contains one last word that is
                                   natuarally/ normally not followed by a delimiter


                                   Then in this case, the while statement would return false as no delimiter is found.  

                                   while( (pos = text.find(delimiter)) !=  std::string::npos)

                                   In order to process this last word ( no need to store it in sWord which is done via substr(0, pos))


                                   So outside the while statement have the following: */


                                   if(text != "") // never a " " (Explained in NOTE GAMMA at the every end if this mental model file).
                                   {
                                     // simply process it here (print it out, count it, or add it to a container such as vector, etc.):
                                       // Process the last word.

                                    // cout << Text << endl;      // Printing the last word.
                                   // count++;                   //  Counting the number of words.
                                   // vWords.push_back(Text);  // pushing each word.

                                   }


/*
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

 //                                 Separate & IMPORTANT 
/************************************************************************************************
 String methods generally fall into two categories:

 1. Information-returning methods:

   .find()
   .substr()
   .length()
   .empty()

   These do NOT modify the original string.

   They return information about the string
   or return a new value.


2. Modifying methods (mutating methods):

   .erase()
   .clear()
   .append()
   .push_back()

   These directly modify the original string.

   Therefore, they do not require assignment.

***************************************************************/


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



/*  ################################################# 2: The Actual Mental Model ##########################################################

    The above CORE CONCEPT = FIXED LINES OF CODE are used for the following utilities:

     - PrintEachWordInString()       // a procedure              // argument is the string.

     - CountWordsInString()        // returns short             // argument is the string.

     - SplitStringIntoVector()    // returns vector<string>    // argument is the string

     - JoinVectorStrings()       // returns string            // argument is the vector & the delimiter.
             

 **  - ReverseWordsInString()    // returns string       // argument is the string.  
         
         Example: the passed string argument is "Ahmad is here"       
         and the string it returns is "here is Ahmad".

      // VERY IMPORTANT COMPREHENDING ITS DESIGN.         // so try to recall what its now before reviewing the notes about it.

    ****************************************************************************************************************************************



   1- To Print the words in a text:      
      Then simply call the procedure:    PrintEachWordInString()  */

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
    
    short pos = 0;   // goes hand in hand with the delimiter.
    string sWord = "";  // goes hand in hand with the delimiter.

    while ((pos = sentence.find(delimiter)) != string::npos) // the while statement evaluates to true when the delimiter is found = its index is found.
    {
        // then, take a substring that is the word ONLY (& without the delimiter after it)
        sWord = sentence.substr(0, pos);

        if (sWord != "")  // never a " "
        {
            cout << sWord << endl;  
        }

        sentence.erase(0, pos + delimiter.length());
    }

    if (sentence != "")   // never a " "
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
    // unless you want to hardcode the string or feed it to the code from somewhere else.

    CountWordsInString(sentence);  // and off course you need to capture the returned value in a variable.

}



// where the implementation is:
short CountWordsInString(string sentence) // Pass by value because the function modifies 'sentence' using erase() after processing it.
{
    short count = 0;

    string delimiter = " ";
    short pos = 0;       // goes hand in hand with the delimiter.
    string sWord = "";   // goes hand in hand with the delimiter.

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




////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 3***- SplitStringIntoVector()  // it takes 2 arguments:  1-The string to manipulate.  2-The delimiter (what you split based on).
//  
// where inside it, you declare the vector that's what's returned.
// To Push the words in a text into a vector:

                                 

vector<string> SplitStringIntoVector(string sentence, const string& delimiter) // Pass by value because the function modifies 'sentence' using erase() after processing it.
{
    vector<string> vWords;  // what's returned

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

    vector <string> vWords = SplitStringIntoVector(sentence, delimiter);
    /*                    |
                          |------>   // to be included at the ebnd, after finishing typing the "return" keyword of the implementing function. */


                          // and then you can, for example, print out the elements inside the vector.
    PrintElementsInVector(vWords);

    return 0;
}





// 4- JoinVectorStrings()   // takes 2 arguments:   1- The vector ALREADY initialized with strings.  2- The delimiter.
                            // with each iteration we accumulate the string element and the delimiter
                            // that could be (a space, a comma and a space, a 3-letter substring, etc.)


//Inside MAIN() have:

int main()
{
    string delimiter = " and ";  // results in      Mohammed and Ali and Fadi
    // string delimiter = " ";   // results in      Mohammed Ali Fadi
    // string delimiter = "###"; // results in      Mohammed###Ali###Fadi

    vector<string> vWords = { "Mohammed", "Ali", "Fadi" };

    string sentence = JoinVectorStrings(vWords, delimiter);
    /*            |
                  |--->  // added at the very end, after finishing typing the "return" keyword of the implementing function. */
    return 0;
}

// where the implementation is:

string JoinVectorStrings(const vector<string>& vWords, const string& delimiter)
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



// ReverseWordsInString()
// Takes a string whose words need to be reversed.
//
// Example:  "Ahmad is here"  
//  becomes  "here is Ahmad"
//
// INSIDE IT:
//
// 1- SplitStringIntoVector()
//    Splits the text into individual words and stores them in a vector.
//
// 2- JoinVectorStringsInReverse()
//    Iterates through the vector in reverse (using an iterator object),
//    accumulates the words into a new string while adding the delimiter,
//    and returns the final reversed string.
//
// Therefore, when solving the problem, we only need to think about
// ****************************************************************************************
// ReverseWordsInString(text) being called.
//
// Where in its implementation, it will have:
//
//     SplitStringIntoVector()
//
//      and then
//
//     return JoinVectorStringsInReverse();
//****************************************************************************************
// 
// instead of thinking in main():
//
//     SplitStringIntoVector();
//     JoinVectorStringsInReverse();
//
// separately one aftrer the other.
//
// The purpose of ReverseWordsInString() is to wrap the lower-level
// functions inside one higher-level function whose name clearly
// describes the operation being performed.

// This is the cleanest approach 


// So Inside MAIN(), have: 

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

    vector<string> vWords = SplitStringIntoVector(text, delimiter);   // splitting strings of the text in a vector.
    /*                   |
                         |-->  // added at the end, after finishing typing the "return" keyword of the implementing function.*/
                         // The vector has now been initialized with individual words.


    return  JoinVectorStringsInReverse(vWords, delimiter);

}


// and the implementation of JoinVectorStringsInReverse() is:

string JoinVectorStringsInReverse(vector<string> vWords, const string& delimiter)  // vector pass by value as iterator will be used.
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

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/* NOTE GAMMA : To fully comprehend why it is:
  
  1- if (sWord == "")    and not  if (sWord == " ") 


  2- if (Text != "")     and not if (Text != " ") 
  
  that is the line immediately after the statement while ((Pos = Text.find(Delimiter)) != std::string::npos)



  Here is the explanation:


  // We check for:
//
// if (sWord != "")
//
// because the text may contain leading spaces or multiple consecutive
// spaces between words.
//
// In such cases, find() may return 0 because the delimiter (space)
// is found at the beginning of the current Text.
//
// Then:
//
// sWord = Text.substr(0, 0);
//
// which means:
// Start at index 0 and take 0 characters.
//
// Therefore, sWord becomes an empty string ("") rather than a valid word.
//
// After that:
//
// Text.erase(0, Pos + Delimiter.length());
//
// becomes:
//
// Text.erase(0, 0 + Delimiter.length());
//
// Since Delimiter is " ", Delimiter.length() is 1.
//
// Therefore:
//
// Text.erase(0, 1);
//
// removes the leading space that caused the problem.
//
// The loop then continues until a valid word is found.




 ********************************************************************************
 * For the line:     if (sentence != "")   :   why it should not be   if (sentence != " "):
 *
 * 
 * By the time execution reaches this statement, the while loop
 * has already processed all words that were followed by a
 * delimiter (space).
 *
 * Case 1 (Normal Case):
 *
 * Input:
 * "This is Ahmad"
 *
 * Iteration 1:
 * sentence = "is Ahmad"
 *
 * Iteration 2:
 * sentence = "Ahmad"
 *
 * The loop now stops because there are no more spaces.
 *
 * Therefore:
 *
 * sentence = "Ahmad"
 *
 * Since:
 *
 * sentence != ""
 *
 * is true, the remaining text ("Ahmad") is processed as the
 * final word.
 *
 *
 * Case 2 (Trailing Delimiter):
 *
 * Input:
 * "This is Ahmad "
 *
 * Eventually:
 *
 * sentence = "Ahmad "
 *
 * The loop finds the final space and extracts:
 *
 * sWord = "Ahmad"
 *
 * Then:
 *
 * sentence.erase(0, Pos + 1);
 *
 * removes:
 *
 * "Ahmad "
 *
 * leaving:
 *
 * sentence = ""
 *
 * Since:
 *
 * sentence != ""
 *
 * is false, the final if-statement is skipped because there is
 * no remaining word to process.
 *
 *
 * Case 3 (Empty String):
 *
 * Input:
 * ""
 *
 * The while loop never executes.
 *
 * When execution reaches:
 *
 * if (sentence != "")
 *
 * sentence is already:
 *
 * ""
 *
 * Therefore the condition evaluates to false and the body is
 * skipped.
 *
 *
 * Case 4 (Only Delimiters):
 *
 * Input:
 * "     "
 *
 * The loop repeatedly removes one leading space at a time.
 *
 * Eventually:
 *
 * sentence = ""
 *
 * Therefore:
 *
 * sentence != ""
 *
 * is false and the body is skipped.
 *
 *
 * Conclusion:
 *
 * The purpose of:
 *
 * if (sentence != "")
 *
 * is to process any remaining text after the loop finishes.
 *
 * In the typical scenario, that remaining text is the final
 * word, which has no delimiter after it.
 ***************************************************************/
























