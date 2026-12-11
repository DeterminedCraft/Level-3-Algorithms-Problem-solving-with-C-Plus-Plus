
#include <iostream>
using namespace std;

/*
 Problem #44

 Write a program to remove all punctuations from a string.

 Original String:
 Welcome to Jordan, Jordan is a nice country; it's amazing.

 Punctuations Removed:
 Welcome to Jordan Jordan is a nice country its amazing

*/

// Punctuations are:        . ? ! , ; : - – — ' ... " " ' ' ( ) [ ] { } /

/* Their corresponding ASCII table values:
  
    
  '.'  = 46   '?'  = 63   '!'  = 33   ','  = 44
  ';'  = 59   ':'  = 58   '-'  = 45   '/'  = 47

  '\'' = 39   '"'  = 34

  '('  = 40   ')'  = 41

  '['  = 91   ']'  = 93

  '{'  = 123  '}'  = 125

*/



/*
 ASCII ranges containing punctuation and symbols:

 33 - 47
 58 - 64
 91 - 96
 123 - 126


*/

// Initial solution NOT OPTIMIZED (Look at the condition, it is ridiculous as farik tasud was not utilized.)



bool IsPunctuation(const string &text, short i)  // short occupies succch little tiny space in memory that passing it by value is ok if not even expected.
{
    return ((char(33) <= text[i] && text[i] <= char(47)) ||    // to negate the whoe thing, wrap with !( )

        (char(58) <= text[i] && text[i] <= char(64)) ||
        (char(91) <= text[i] && text[i] <= char(96)) ||
        (char(123) <= text[i] && text[i] <= char(126)));
}

string RemovePunctuationsFromString(string text) //pass by value as the name of the function suggests changes to the string.
{
    string SumSentencce;
    // since each punctuation is a single character, then interate through the string itself (a string is an array of characters)
    for (short i = 0; i < text.length(); i++)
    {
        if (!IsPunctuation(text, i))

        {
            SumSentencce += text[i];
        }

    }

    return SumSentencce;
}




int main()
{
    string text = "Welcome to Jordan, Jordan is a nice country; it's amazing.";

    string SentenceWithNoPunctuation = RemovePunctuationsFromString(text);

    cout << "Original String:\n";
    cout << text << endl;

    cout << "\nPunctuations Removed:\n";
    cout << SentenceWithNoPunctuation << endl;



    return 0;
}


// Initial solution NOT OPTIMIZED (Look at the condition, it is ridiculous as farik tasud was not utilized.)
//string RemoveAllPunctuationsFromString(string text) //pass by value as the name of the function suggests changes to the string.
//{
//    string SumSentencce;
//    // since each punctuation is a single character, then interate through the string itself (a string is an array of characters)
//    for (short i = 0; i < text.length(); i++)
//    {
//        if (!((char(33) <= text[i] && text[i] <= char(47)) ||    // to negate the whoe thing, wrap with !( )
//
//            (char(58) <= text[i] && text[i] <= char(64)) ||
//            (char(91) <= text[i] && text[i] <= char(96)) ||
//            (char(123) <= text[i] && text[i] <= char(126))))
//
//        {
//            SumSentencce += text[i];
//        }
//
//    }
//
//    return SumSentencce;
//}
//
//
//
//
//int main()
//{
//    string text = "Welcome to Jordan, Jordan is a nice country; it's amazing.";
//
//    string SentenceWithNoPunctuation = RemoveAllPunctuationsFromString(text);
//
//    cout << "Original String:\n";
//    cout << text << endl;
//
//    cout << "Punctuations Removed:\n";
//    cout << SentenceWithNoPunctuation << endl;
//
//
//
//    return 0;
//}





















