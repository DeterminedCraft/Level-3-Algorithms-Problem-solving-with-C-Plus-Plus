
#include <iostream>
#include <string>  // needed for substr()
#include <vector>   // inevitable for using vectors.
using namespace std;


/*  JoinVectorStrings() function

            - it takes 2 arguments: this vector & the delimiter.
              where it iterates through each & every element of the vector adding the delimiter each time between them
              accumulating them so that a complete string containing delimiters between each word IS RETURNED.

           */



           /***************************************************************
            Problem #39

            Write a program to join a vector of strings into a single string
            using a delimiter.

            Example output:

            Vector after join:
            Mohammed Faid Ali Maher

            // or also try
            Mohammed###Ali###Fadi
            ***************************************************************/




string JoinVectorStrings(const vector<string>& vWords, const string& delimiter)   // vector passed by constant reference.   
{
    if (vWords.size() == 0)   // in case that the vector is empty (expecially if the vector gets initialized dynamically from somewhere).
    {
        return "";
    }

    string SumSentence; // what's returned  //akin to  int sum = 0; for summing up numbers.  // the string variable here does NOT store indeterminant (garbage) value. as this sepcific to numerical types
    //  string sentence = ""; // same thing but avoid.    // the string variable here does NOT store indeterminant (garbage) value                   
    for (const string& word : vWords)
    {
        SumSentence = SumSentence + word + delimiter;  // WARNING: This will result in an extra delimiter added to the last word/ element in the vector. We'll need to have one extra step that erases it.
    }

    return SumSentence.substr(0, SumSentence.length() - delimiter.length()); // -1 only removes the last element in the string. so what if the delimiter got more than one charadcter ? (for example ##). Plus, avoid hardcoding.
    //return SumSentence.substr(0, sentence.length() - 1);  // will not work, ex: try a seperator that is '##' // plus this is hardcoding.
    // this is bad because if the delimiter is more than one character, then it is not going to work as only the first character of the delimiter will be deleted..
    // 
    // we can not use erase() as we have to provide 2 arguments: (assuming that erase can not take one argument which is incorrect)
 //  - an index from where you start erasing.
 //  - the number of elements to erase starting from the index in the first argument.                                                   // since .length() starts from 1.
}

int main()
{
    string delimiter = " and ";  // results in      Mohammed and Ali and Fadi
    // string delimiter = " ";  // results in         Mohammed Ali Fadi
    //string delimiter = "###";  // results in          Mohammed###Ali###Fadi

    vector<string> vWords = { "Mohammed", "Ali", "Fadi" };

    string sentence = JoinVectorStrings(vWords, delimiter); // reminder : so only an array, when passed as argument to the calling function, is automatically passed along with its address in memory. this applies to arrays and not vectors
    /*           |
                 |---> // added at the very end, after finishing typing the "return' keyword of the implementing function.


    */
    cout << "\nVector after join: \n";
    cout << sentence << endl;


    return 0;
}


