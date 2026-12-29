
#include <iostream>
#include <string>  
#include <vector>   // a MUST for using vectors.
using namespace std;

/*
 Problem #41


 Write a program to read a string and reverse its words.

 Example:

 Please Enter Your String?
 Mohammed Abu-Hadhoud I'm From Jordan

 String after reversing words:
 Jordan From I'm Abu-Hadhoud Mohammed

*/


// Use the function:   ReverseWordsInString()  //that takes the string as argument.  and returns the SAME string but with the reversed words
// 
// Where its implementation contains the functions:
//
//  - SplitStringIntoVector().
//   
//  - return JoinVectorStringsInReverse().
// 
//  where for the latter, we iterate through the vector in reverse (using an iterator object), 
//  adding the delimtier on each iteration accumulating the string along the way
//  so that it is the reversed string returned.

// This is THE CLEANEST approach & is in accordance with the documented mental model.

string ReadStringValue(const string& message)  // Pass by constant reference.
{
    string value; // what's returned.

    cout << message;
    getline(cin, value);
    cout << endl;

    return value;
}




bool ValidateStringInRange(const string& value, short MinNumOfCharacters, short MaxNumOfCharacters) // pass by const. ref. as 'value' is ONLY used for comparison against the range (not worth creating a nw memory space for it just for thjat)
{
    return (MinNumOfCharacters <= value.length() && value.length() <= MaxNumOfCharacters);
}




string ReadStringInRange(const string& message, short MinNumOfCharacters, short MaxNumOfCharacters) // pass by const. ref. //ranges ALWAYS passed by value
{
    string value; // what's returned

    value = ReadStringValue(message); // 'value' is to be IMMEDIATELY validated against the range, in the while condition.

    while (!ValidateStringInRange(value, MinNumOfCharacters, MaxNumOfCharacters))
    {
        cout << "Error- The number of characters entered should be between " << MinNumOfCharacters << " & " << MaxNumOfCharacters << endl;
        value = ReadStringValue(message);
    }

    return value;
    // the above block of code is to be sequentially composed line by line. & at the end, implement all the functions.
}



char ReadCharacter(const string& message)   // pass by const. ref.  // NOTICE: we never included the other function whose purpose is to range evaluate the input as we do not need range evaluation for this problem.
{
    char character;  // what is returned.

    cout << message;
    cin >> character;
    cout << endl;

    return character;
}


vector<string> SplitStringsInVector( string text, const string& delimiter)  // pass by value as .erase() will be used.
{
    vector<string> vWords;   // what's returned.
    
    short pos = 0;  // goes hand in hand with thew delimiter.
    string sWord = "";  // goes hand in hand with the delimiter.

    while ((pos = text.find(delimiter)) != string::npos) // true of the index of the delimiter is found (= if the delimiter exists)
    {
        sWord = text.substr(0, pos);  // stores the individual word by itself without the delimiter.

        if (sWord != "")  // checks that the stored word isn't an empty space esp. if you have "Fadi       Sally         Suzy" for example.
        {
            vWords.push_back(sWord);  // then process it.
        }

        // after processing each single word, erase from 0 and including the word pLUS the delimiter that comes after it
        text.erase(0, pos + delimiter.length());
    }

    

    // the problem is that, we will keep on erasing from the original string
    // to the point, where it only contains one last word which normally id not followed
    // by a delimited. This means that trhe while loop will return false and that this last word
    // not getting stored inside sWord variable.

    // to overcome such obstacle:
    if (text != "")  // as long as text now contains an actual value
    {
        vWords.push_back(text);
    }

    return vWords;
}

string JoinVectorStringsInReverse( vector<string> vWords, const string &delimiter)  // vector pass by value as iterator will be used.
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



string ReverseWordsInString(const string& text)
{
    string delimiter = " ";

    vector<string> vWords = SplitStringsInVector(text, delimiter);   // splitting strings of the text in a vector.
/*                   |
                     |-->  // added at the end, after finishing typing the "return" keyword of the implementing function.*/
  // The vector has now been initialized with individual words.


    return JoinVectorStringsInReverse(vWords, delimiter);


}



int main()
{
    short MinNumOfCharacters = 1;
    short MaxNumOfCharacters = 1000;
    string text = ReadStringInRange("Please Enter Your text: ", MinNumOfCharacters, MaxNumOfCharacters);


    string StringWithReversedWords = ReverseWordsInString(text);

    cout << "String after reversing words:\n";
    cout << StringWithReversedWords << endl;

    return 0;
}




/*  totally separate
*   
*   PrintEachElementInVectorInReverse(vWords);   // include it in the mental model (that the title itself invokes the usage of an iterator to 
                                                 // to iterate in the container (vector in this case) in reverse..



*/




// The following is the old way of thinking:
// 
// 
// Call a function named ReverseWordsInString() that returns string
// where in its implementation:-
// 
//   1- call the MENTAL MODEL SplitString() that splits words into a vector.
//   2- then, call the MENTAL MODEL JoinString() that will this time backwardly join the string elements with the delimiter.
//            itr returns a string.









