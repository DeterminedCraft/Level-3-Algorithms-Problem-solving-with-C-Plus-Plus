                                                                                                                                                                                                                                                                                   

#include <iostream>
#include <string>
#include <vector>  // inevitable for handling vectors.
using namespace std;

/*
 Problem #42

 Write a program to replace words in a string.

 Original String:
 Welcome to Jordan , Jordan is a nice country

 String After Replace:
 Welcome to USA , USA is a nice country

 NOTE: do NOT use the .replace() buit-in C++ function or an other equivalent one.

*/


// SOLUTION AS OF DECEMBER 2Nd 2026

vector<string> SplitStringInVector(string text, const string& delimiter) // passing by value as we'll use the .erase() method.
{
    vector<string> vWords; // what's returned.

    short pos = 0;    // goes hand in hand with the delimiter
    string sWord;   // goes hand in had with the delimiter

    while ((pos = text.find(delimiter)) != string::npos) // true if the index of the delimiter is found = the delimiter is found
    {
        // in this case, take a substring from index 0 and including the word WITHOUT the delimiter that comes after it.
        sWord = text.substr(0, pos); // takes a substring, from index 0, that is the word without the delimter that comes after it.

        // now, a quick check that the sWord is not an empty spacce
        if (sWord != " ")
        {
            // then process the word:
            vWords.push_back(sWord);

        }

        // immediately after the word is processed, delete it PLUS the delimiter that comes after it.
        text.erase(0, pos + delimiter.length());

    }

    // now we gonna keep on erasing & erasing
    // till we reach a point that the string text contains ONLY one word where logic tells us that normally it should not be followed by a delimiter
    // this will cause the while loop (again- when the text contains only one word) to return false.
    // this means that unfortunately this last word will not be stored into the sWord variable.

    // to overccome this issue:
    if (text != "")  // as long as the last word stored in text 
    {               // has an actual value instead of a space(s), then process it immediately ( no need to store it again in sWord as it is already stored in text
        vWords.push_back(text);
    }

    return vWords;
}


string LowerString(string value)  // pass by value
{
    string SumLowerString;

    for (short i = 0; i < value.length(); i++)
    {
        SumLowerString += tolower(value[i]);
    }

    return SumLowerString;
}

vector<string> ReplaceWantedWordsWithDesiredInVector(vector<string> vWords, const string& StringToReplace, const string& ReplaceTo, bool MatchCase = true)  // pass vector by value as the name of the function suggests
{                                                    // included an optional parameter named MatchCase (has to be given a value since it is optional).

    for (string& word : vWords)      // So by default, CaseMatch is activated.
    {
        if (MatchCase)
        {
            if (word == StringToReplace)   // Block of code for matching exact case.
            {
                word = ReplaceTo;
            }
        }

        else
        {
            if (LowerString(word) == LowerString(StringToReplace))     // Block fo code for ignoring ccase sensitivity.
            {
                word = ReplaceTo;
            }

        }
    }

    return vWords;
}


string JoinStringsInVector(vector<string> UpdatedvWords, const string& delimiter)
{
    // so we iterate through the vector 
    // with every single iteration we add the delimiter and we accumulate .
    string SumSentence; // akin to  int sum = 0; 

    for (const string& word : UpdatedvWords)
    {
        SumSentence += word + delimiter;    // the problem is that the final complete string will have a delimiter attached at the very end so we need to get rid of it
    }
    return SumSentence.substr(0, SumSentence.length() - delimiter.length());
}


string ReplaceWordsInString(string text, const string& StringToReplace, const string& ReplaceTo)  // pass by value as we're going to change the string.
{
    string delimiter = " ";

    vector<string> vWords = SplitStringInVector(text, delimiter);
    /*                   |
                         |---->  // to be added at the very end, after finishing typing the "return" keyword of the implementing function*/

                         // the vector variable 'vWords' is now initialized with elements that are the individual words in the string given.

                         // now, we iterate through the elements of the vector (that are the words stored in the vector)
                         // with every iteration we check whether the element matches the string to replace
                         // if it does, then we replace it with the desired string

    vector<string> UpdatedvWords = ReplaceWantedWordsWithDesiredInVector(vWords, StringToReplace, ReplaceTo); // you could add "false" as an argument to ignore case. 
    // as default parameter is implemented (bool MatchCase = true)
    /*                     |
                           -----> // to be added at the very end, after finishing typing the "return" keyword of the implementing function          */

                           // the vector variable 'UpdatedvWords' is now initialized with the desired words.

    return JoinStringsInVector(UpdatedvWords, delimiter);
}






int main()
{
    string text = "Welcome to jordan , Jordan is a nice country";

    string StringToReplace = "jordan";
    string ReplaceTo = "USA";

    string SentenceWithReplacedWords = ReplaceWordsInString(text, StringToReplace, ReplaceTo); // a default parameter is implemented (bool MatchCase = true)



    cout << "String before Replace: \n";
    cout << text << endl;


    cout << "\nString AFTER Replace: \n";
    cout << SentenceWithReplacedWords << endl;

    return 0;
}


// THIS IS SOME EARLIER SOLUTION;

//vector<string> SplitString( string text, const string& delimiter)  // pass b value as we are using the erase method on the text.
//{
//    vector<string> vWords;   // what's returned.
//
//    short pos = 0; // goes hand in hand with the delimiter
//    string sWord = "";  // goes hand in hand with the delimiter
//
//    while (  (pos = text.find(delimiter))   != string::npos) // if the delimiter is found = if the index of the delimter is found
//    {
//        sWord = text.substr(0, pos);   // take a substring from index 0 and including the word but NOT the delimiter after it.
//
//        if (sWord != "")   // if the delimiter is not an empot space. Esp useful if ou have something such as "Adam      Suzi         maher"
//        {
//            // then in this case, process the word stored in the sWord variable.
//            vWords.push_back(sWord);
//        }
//
//        // after procesing is complete, erase the entire word PLUS the delimiter that comes after it.
//         text.erase(0, pos + delimiter.length());
//    }
//
//    // now there come a point where we have erased so mucch from the text that onl one word is left.
//    // since, normall speaking, the last word is not followed b a delimiter
//    // this will caus the while statement to return false as a delimiter can not be founf meaning that the sWord variable will not stoire this last word
//    // to overccome this issue:
//
//    if (text != "")
//    {
//        vWords.push_back(text);
//    }
//
//    return vWords;
//}
//
//
//string JoinStrings(const vector<string>& vWords, const string& delimiter)
//{
//    string SumString; // aking to int sum = 0. However, with strings there is no need to initialize with "" as indeterminant values apply to numerical values only.
//
//    for (const string &word : vWords)
//    {
//        SumString += word + delimiter;
//    }
//
//    return SumString;
//}
//
//
//
//
//string LowerAllString(string text) // pass by value.
//{
//    for (size_t i = 0; i < text.length(); i++)
//    {
//        tolower(text[i]);  // to lower is a member mutating function that permanantl changes what it acts upon (as opposed to a returning function)
//    }
//
//    return text;
//}
//
//
//
//string ReplaceWithDesiredWordsInVector( vector<string> vWords, const string& StringToReplace, const string& ReplaceTo, bool MatchCase = true )
//{
//    
//        for (string &word : vWords)
//        {
//            if (MatchCase)
//            {
//                if (word == StringToReplace)
//                {
//                    word = ReplaceTo;
//                }
//            }
//            
//
//            else if (LowerAllString(word) == LowerAllString(StringToReplace))
//            {
//                word = ReplaceTo;
//            }
//        
//    }
//
//        return JoinStrings(vWords, " ");
//}
//
//int main()
//{
//    string text = "Welcome to Joran , Jordan is a nice country";
//    string delimiter = " ";
//
//    string StringToReplace = "Jordan";
//    string ReplaceTo = "USA";
//
//    vector<string> vWords = SplitString(text, delimiter);
///*                   |
//                     |-------> // added at the evry end, after finishing tping the "return" keword of the implementing function */
//
// // the vector variable 'vWords' is now initialized with words
//
// // now, walk throught each element of the vector, replacing the target words with the desired ones:
// 
//
//    string StringWithReplacedWords = ReplaceWithDesiredWordsInVector(vWords, StringToReplace, ReplaceTo);
//
//    cout << "Original String: \n";
//    cout << text << endl;
//
//    cout << "\nString after replacement with desired words: \n";
//    cout << StringWithReplacedWords << endl;
//
//
//
//
//    return 0;
//}





// THIS IS SOME EARLIER SOLUTION;

//vector<string> SplitString( string text, const string& delimiter)  // pass b value as we are using the erase method on the text.
//{
//    vector<string> vWords;   // what's returned.
//
//    short pos = 0; // goes hand in hand with the delimiter
//    string sWord = "";  // goes hand in hand with the delimiter
//
//    while (  (pos = text.find(delimiter))   != string::npos) // if the delimiter is found = if the index of the delimter is found
//    {
//        sWord = text.substr(0, pos);   // take a substring from index 0 and including the word but NOT the delimiter after it.
//
//        if (sWord != "")   // if the delimiter is not an empot space. Esp useful if ou have something such as "Adam      Suzi         maher"
//        {
//            // then in this case, process the word stored in the sWord variable.
//            vWords.push_back(sWord);
//        }
//
//        // after procesing is complete, erase the entire word PLUS the delimiter that comes after it.
//         text.erase(0, pos + delimiter.length());
//    }
//
//    // now there come a point where we have erased so mucch from the text that onl one word is left.
//    // since, normall speaking, the last word is not followed b a delimiter
//    // this will caus the while statement to return false as a delimiter can not be founf meaning that the sWord variable will not stoire this last word
//    // to overccome this issue:
//
//    if (text != "")
//    {
//        vWords.push_back(text);
//    }
//
//    return vWords;
//}
//
//
//string JoinStrings(const vector<string>& vWords, const string& delimiter)
//{
//    string SumString; // aking to int sum = 0. However, with strings there is no need to initialize with "" as indeterminant values apply to numerical values only.
//
//    for (const string &word : vWords)
//    {
//        SumString += word + delimiter;
//    }
//
//    return SumString;
//}
//
//
//
//
//string LowerAllString(string text) // pass by value.
//{
//    for (size_t i = 0; i < text.length(); i++)
//    {
//        tolower(text[i]);  // to lower is a member mutating function that permanantl changes what it acts upon (as opposed to a returning function)
//    }
//
//    return text;
//}
//
//
//
//string ReplaceWithDesiredWordsInVector( vector<string> vWords, const string& StringToReplace, const string& ReplaceTo, bool MatchCase = true )
//{
//    
//        for (string &word : vWords)
//        {
//            if (MatchCase)
//            {
//                if (word == StringToReplace)
//                {
//                    word = ReplaceTo;
//                }
//            }
//            
//
//            else if (LowerAllString(word) == LowerAllString(StringToReplace))
//            {
//                word = ReplaceTo;
//            }
//        
//    }
//
//        return JoinStrings(vWords, " ");
//}
//
//int main()
//{
//    string text = "Welcome to Joran , Jordan is a nice country";
//    string delimiter = " ";
//
//    string StringToReplace = "Jordan";
//    string ReplaceTo = "USA";
//
//    vector<string> vWords = SplitString(text, delimiter);
///*                   |
//                     |-------> // added at the evry end, after finishing tping the "return" keword of the implementing function */
//
// // the vector variable 'vWords' is now initialized with words
//
// // now, walk throught each element of the vector, replacing the target words with the desired ones:
// 
//
//    string StringWithReplacedWords = ReplaceWithDesiredWordsInVector(vWords, StringToReplace, ReplaceTo);
//
//    cout << "Original String: \n";
//    cout << text << endl;
//
//    cout << "\nString after replacement with desired words: \n";
//    cout << StringWithReplacedWords << endl;
//
//
//
//
//    return 0;
//}


