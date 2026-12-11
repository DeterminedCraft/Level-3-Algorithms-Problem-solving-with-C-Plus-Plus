
#include <iostream>
#include <string>
#include <vector>   // inevitable for using vectors.
using namespace std;


/*
 Problem #42

 Write a program to replace words in a string.

 Original String:
 Welcome to Jordan , Jordan is a nice country

 String After Replace:
 Welcome to USA , USA is a nice country

 Utilize the .replace() built-in function in the C++ library,.

*/
 
// *** This is an EXTREMELY IMPORTANT EXAMPLE THAT IS USED ALL THE TIME ANWHERE IN DEVELOPMENT.


string ReplaceWordsInStringUsingBuiltInFunction(string text, const string &StringToReplace, const string &ReplaceTo)  // passing by value as the name of the function suggests.
{
    short pos = 0; // initializing it here.

    while ((pos = text.find(StringToReplace))     != string::npos) // If the index of the string to replace exists = if the string to replace exists.
    {
        text.replace(pos, StringToReplace.length(), ReplaceTo);  
    }

    return text;
}

// added the below to the already existing mental model:
// 
// You may wonder why we don't need something like:
// modifiedText = text.replace(pos, StringToReplace.length(), ReplaceTo);
//
// The reason is that replace() is a mutating member function. It directly modifies
// the string object it is called on (text) rather than creating and returning a
// separate modified string. Therefore, after:
//
// text.replace(pos, StringToReplace.length(), ReplaceTo);
//
// the local string variable 'text' already contains the replacement. Since 'text'
// was passed by value, only the function's local copy is modified, while the
// caller's original string remains unchanged. The modified copy is then returned
// by the function via 'return text;'.
// 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Also add the below notes to the already existing mental model:
// 
// alternatively the above block could be composed as in: 
// 
// It is crucial to understanding it as is before reading the explanation comments below it:
string ReplaceWordsInStringUsingBuiltInFunction(string text, const string& StringToReplace, const string& ReplaceTo)
{
    short pos = text.find(StringToReplace);

    while (pos != string::npos)
    {
        text.replace(pos, StringToReplace.length(), ReplaceTo);
        pos = text.find(StringToReplace);
    }

    return text;
}
// explanation: ( but look at your original query  as ou may want to include our own stle or wording and understanding)
// Link:   https://copilot.cloud.microsoft/chat/share/eyJzaGFyZUlkIjoiYmI2M2I3M2MtYjRjZS00Y2MzLWI2YjktOWEyNzk2MmM4MTk2IiwiY29udmVyc2F0aW9uSWQiOiI5NGY4YWJhYS00OGM0LTRiZjUtYTZlOC1hOTk5ZWRlYjlkMWUifQ%3D%3D
// Alternatively, we could perform the first search before entering the while loop:
//
// short pos = text.find(StringToFind);
//
// while (pos != string::npos)
// {
//     text.replace(pos, StringToFind.length(), ReplaceTo);
//
//     // Since find() is outside the while condition, it executes only once
//     // before the loop starts. Therefore, we must explicitly update 'pos'
//     // inside the loop so that the next iteration searches again for the
//     // next occurrence of the word to replace.
//
//     pos = text.find(StringToFind);
// }
//
// Without updating 'pos', it would keep its previous value indefinitely.
// For example, if pos were 5 during the first iteration, the condition:
//
// while (pos != string::npos)
//
// would continue to evaluate using that same value (5) on every iteration,
// potentially causing an infinite loop.
//
// This is why the more compact version:
//
// while ((pos = text.find(StringToFind)) != string::npos)
//
// is often preferred. It automatically performs a new search and updates
// 'pos' at the beginning of every iteration, so there is no need to
// manually update 'pos' inside the loop.


int main()
{
    string text = "Welcome to Jordan , Jordan is a nice country";
    string StringToReplace = "Jordan";
    string ReplaceTo = "USA";

    string ReplacedText = ReplaceWordsInStringUsingBuiltInFunction(text, StringToReplace, ReplaceTo);


    cout << "\nOriginal String : \n";
    cout << text << endl;

    cout << "\nString After Replace : \n";
    cout << ReplacedText << endl;




    return 0;
}






















//7/====================================================================================================================================
/* 
 Below: Here we're not using some ready built-in function. So as to strengthen logic and coding skills.
           
           - Split the words into a vector;    using SplitStrings() that returns a vector.

           - Iterate throught the vector, replacing the target word(s) with the desired one(s).



*/
/* 

vector<string> SplitStrings(string text, const string &delimiter) // passing text by value as we're going to keep on erasing from it.
{
    vector<string> vWords;  // what's returned.
    
    short pos = 0; // goes hand in hand with the delimiter
    string sWord = "";   // goes hand in hand with the delimiter.

    while ((pos = text.find(delimiter)) != string::npos)  // returns true if the index of the delimiter has been found (if it finds the delimiter)
    {
     // if the delimiter is found, take a substring that it the word witout the delimiter. Then, stored it in sWord variable.
        sWord = text.substr(0, pos);

        if (sWord != "")   // now, make sure that the stored value is not empty space(s). Especially useful when having a text such as "Ahmad     Moe     ai"
        {
            // then process it:
            vWords.push_back(sWord);
        }

        // NOW IMMEDIATELY, erase the processed word plus the delimiter that comes after it.
        text.erase(0, pos + delimiter.length());

    }

    // so far, we've kept on erasing to the point where the original text contain onlyy one word
    // that can not be stored in the sWord variable and processed as 
    // the last word is not usually followed b a delimiter
    // to overcome this obstacle:

    if (text != "")   // as long as the last word is not an empty space
    {
        vWords.push_back(text);
    }

    return vWords;    
}


vector<string> UpdateVector(vector<string> vWords, const string &WordToReplace, const string &desiredWord)  // pass by value as we're making changes to the vector
{
    for ( string& word : vWords)  // pass by ref. // passing by constant referene is not going to work as the value of word will be overriden when possible.
    {
        if (word == WordToReplace)
        {
            word = desiredWord;
        }

        if (word == WordToReplace + ',')  // If the give string was  "Welcome to Jordan, Jordan is a nice country"  // notice "Jordan,"
        {                                // instead of "Welcome to Jordan , Jordan is a nice country"      // but here "Jordan ,"
            word = desiredWord + ',';
        }
    }

     return vWords;
}


void PrintEachWordInVector(const vector<string>& VupdatedVector)
{
    for (const string& word : VupdatedVector)
    {
        cout << word << " ";
    }

    cout << endl;
}




int main()
{
    string text = "Welcome to Jordan , Jordan is a nice country";
    string delimiter = " ";

    vector<string> vWords = SplitStrings(text, delimiter);
//                  |
//                  |--> // added at the end, after finishing typing the "return" keyword of the implementing function.
   
  // The vector variable  'vWords' is now initialized with words.

  
  

  // Now, the idea is that iterate through each & every element of the vector
    // and replacing the wanted word(s) with the desired one(s)
  
    string WordToReplace = "Jordan";
    string desiredWord = "USA";

    vector<string> VupdatedVector = UpdateVector(vWords, WordToReplace, desiredWord);

    PrintEachWordInVector(VupdatedVector);  // Nevertheless, if it involves ANYTHING ELSE OTHER THAN PRINTING IN ORDER
    // such as, but not limited to, printing backwards or joining string with #, etc.
    // then use the function JoinStrings() that return a string.


    return 0;
}

*/
