
#include <iostream>
#include <vector>
#include <string>  // will give access to a few functions used here (stod, stoi, stof, to_string)
using namespace std;


/*  Mental Model :
 ****************************************************************************************************************
    ConverDatatLineToRecord()  // Simply read line by line without thinking too much outside of what's written below:
 ****************************************************************************************************************





 *****************************************************************************************************************
      Here is simply the MENTAL MODEL SKELETON (Not to bore you !) & all of it's DETAILED EXPLANATIONS are below:
  


   int main()
   {
      string DataLine = "A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000";
                                                                 // all you need is the data line as,
      stUserInfo UserInfo = ConvertDataLineToRecord(DataLine);  // ,you do the inevitable core splitting operation in the implementation plus the step for initializing the member variables with the appropriate values of the vector elements  wrapped inaside another function for optimization which is what is returned.
   }



    // Where the implementation is:
 
  stUserInfo ConvertDataLineToRecord(const string& DataLine, string delimiter = "#//#") // noce tithe OPTIONAL PARAMETER as the value #//# is the expected one !
  {

     vector<string> vWords = SplitStringIntoVector(DataLine, delimiter);

    return CreateRecordUserInfo(vWords);
  }
 

 // where the implementation of CreateRecordUserInfo()  
 // (Example implementation):

   stUserInfo CreateRecordUserInfo(const vector<string>& vWords)
{
    stUserInfo UserInfo;

    UserInfo.AccountNumber = vWords[0];
    UserInfo.PinCode = vWords[1];
    UserInfo.Name = vWords[2];
    UserInfo.PhoneNumber = vWords[3];
    UserInfo.AccountBalance = stod(vWords[4]);

    return UserInfo;
}
 

  Now, below are the very detailed explanations:
 * *****************************************************************************************************************************
 * 
    Assume that you're simply given the string data line:
    "A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000";

    and you need to convert it to a record.

    The CORE idea:
    Split this string into a vector. This is the FUNDEMENTAL BASIC STEP.
    so that each element in the vector now represents a piece of data
    (First element is A150,    Second is 1234,   Third is Mohammed Abu-Hadhoud, etc.)

    Thereafter, initialize each member variable inside the structure with the element in vector.



    **** Inside MAIN(),  you will have:


 int main()
{
    string DataLine = "A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000";

    stUserInfo UserInfo = ConvertDataLineToRecord(DataLine);  // In implementation, the [OPTIONAL PARAMETER] string delimiter = "#//#; is used as it's expected, by defualt, for the data line provided to have the //#// delimiter which it indeed does as shown on the line above. If a different delimiter is used in the dataline which is unusual, discouraged, and not recommended at all, then we have no choice but to pass a second argument of this unusual value of the delimiter unfortunate;ly.
                  |
                  |-->  // added at the very end, after finishing typing the "return" keyword of the implementing function.

   // IMPORTANT: The variable 'UserInfo' of the structure user-defined data type is now initialized with a SINGLE RECORD(important).

}



    The implementation is:

      // reminder:  the given Data Line is = "A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000";

  stUserInfo ConvertDataLineToRecord(const string &DataLine, string delimiter = "#//#")   // Passing by constant reference is correct & YOU SHOULD.
  {
    vector<string> vWords = SplitStringIntoVector(DataLine, delimiter);
                    |-----> // added at the very end after finshing tying the "return" keyword of the implementing function.

  // The vector variable 'vWords' is now initialized with elements ( each element is a piece of data).

  return  CreateRecordUserInfo(vWords);  // here a function is preferred over a procedure
                                         // where for a procedure,
                                         //you'd declare the variable, you want to initialize, above its calling
                                         // and then implement the passed argument by reference.
                                        // so that the variable inside main is initialized.


  }


*/
////////////////////////////////////////////////////////////////////////////////////


/*******************************************************
 Problem #46:

 Write a program to convert line data to a record and print it.

 Sample Input:

 Line Record is:
 A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000


 The following is the extracted client record:

 Account Number: A150
 Pin Code      : 1234
 Name          : Mohammed Abu-Hadhoud
 Phone         : 079999
 Account Balance: 5270

********************************************************/

struct stUserInfo
{
    string AccountNumber;
    string PinCode;
    string name;
    string PhoneNumber;
    double AccountBalance;
};
// so far, only a structre user-defined data type data type has been created and nothing more.
// the next natural step, is declaring a variable of this structur user-deinfed data type.
//
// But the main question is - Where to declare it ?
// if it's going to be initialized directly, then do it in MAIN()
// it it's going to be initialized via reading user input, then declare it inside a reading fuction of the structure user-defined data type, that returns this variable.

// Not exactly any of these two. Hence, use your judgement (it's easy).



// Below: The idea is that we split the Data Line into a vector
// and then, each element in the vector (piece of data) is made the value of some member variable inside the structure.

vector<string> SplitStringIntoVector(string DataLine, const string& delimiter)  // passing the string by value as we will use .erase() non-stop on it.
{

    vector<string> vWords;  // what is returned.

    short pos = 0;  // goes hand in hand with te delimiter.
    string sWord;  // goes hand in hand with the delimiter.

    while ((pos = DataLine.find(delimiter)) != string::npos) // returns true if the index of the delimiter is found (= if delimiter is found)
    {
        // then in this case, take a substring from index 0 and including the word without the delimiter that comes after it.
        sWord = DataLine.substr(0, pos);

        if (sWord != "")   // jsut a quicj check to ensure that the value is not an empty space. Esp useful when having for example "Adeel       ni     dd"
        {
            // then process it:
            vWords.push_back(sWord);
        }

        // Now, IMMEDIATELY after processing, erase from index 0 to and includding the processed word PLUS the delimiter that comes after it:
        DataLine.erase(0, pos + delimiter.length());
    }

    // Now, there comes a point where after keeping on erasing and erasing
    // the DataLine string will contain only one word where it is the NORMAL & EXPECTED not to have any delimter entailing it
    //this means that while condition rturns false (as no delimiter is found) resulting in the last word 
    //not stored in sWord variable so that it could be processed.
    // to overcome this issue:
    if (DataLine != "")   // as long as the last word is not some empty space(s)
    {
        // then simply, just process it right away.
        vWords.push_back(DataLine);
    }

    return vWords;
}


stUserInfo CreateRecordUserInfo(const vector<string>& vWords) // pass by constant reference.
{
    stUserInfo UserInfo;  // what's returned. the next natural step of declaring a variable of the structure user-defined data type.

    UserInfo.AccountNumber = vWords[0];
    UserInfo.PinCode = vWords[1];
    UserInfo.name = vWords[2];
    UserInfo.PhoneNumber = vWords[3];
    UserInfo.AccountBalance = stod(vWords[4]);  //cast string to double.

    return UserInfo;

}



// reminder:        DataLine = "A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000";
stUserInfo ConvertDataLineToRecord(const string& DataLine, string delimiter = "#//#")  // Passing by constant reference is correct & YOU SHOULD.
{
    vector<string> vWords = SplitStringIntoVector(DataLine, delimiter);
    /*                   |-----> // added at the very end after finshing tying the "return" keyword of the implementing function.*/

        // The vector variable 'vWords' is now initialized with elements ( each element is a piece of data).

    return  CreateRecordUserInfo(vWords);  // a function is preferred over a procedure where you implement the passed argument by reference.



}



void PrintClientRecord(const stUserInfo& UserInfo)
{
    cout << "The following is the extracted client record:\n\n";
    cout << "Account Number: " << UserInfo.AccountNumber << endl;
    cout << "Pin Code      : " << UserInfo.PinCode << endl;
    cout << "Name          : " << UserInfo.name << endl;
    cout << "Phone         : " << UserInfo.PhoneNumber << endl;
    cout << "Account Balance: " << UserInfo.AccountBalance << endl;
}




int main()
{
    string DataLine = "A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000";

    stUserInfo UserInfo = ConvertDataLineToRecord(DataLine);  // In implementation, the [OPTIONAL PARAMETER] string delimiter = "#//#; is used.
    /*            |
                  |-->  // added at the very end, after finishing typing the "return" keyword of the implementing function. */

                  // The variable 'UserInfo' of the structure user-defined data type is now initialized with a SINGLE RECORD(important).

    PrintClientRecord(UserInfo);


    return 0;
}






/* // some old solution -try to delete it asap after eviewing it.

struct stUserInfo
{
    string AccountNumber;
    string PinCode;
    string name;
    string PhoneNumber;
    double AccountBalance;
};
// so far, only a structre user-defined data type data type has been created and nothing more.
// the next natural step, is declaring a variable of this structur user-deinfed data type.
//
// But the main question is - Where to declare it ?
// if it's going to be initialized directly, then do it in MAIN()
// it it's going to be initialized via reading user input, then declare it inside a reading fuction of the structure user-defined data type, that returns this variable.

//


vector<string> SplitStringIntoVector(string DataLine, const string& delimiter)  // passing the string by value as we will use .erase() non-stop on it.
{

    vector<string> vWords;  // what is returned.

    short pos = 0;  // goes hand in hand with te delimiter.
    string sWord;  // goes hand in hand with the delimiter.

    while ((pos = DataLine.find(delimiter)) != string::npos) // returns true if the index of the delimiter is found (= if delimiter is found)
    {
        // then in this case, take a substring from index 0 and including the word without the delimiter that comes after it.
        sWord = DataLine.substr(0, pos);

        if (sWord != "")   // jsut a quicj check to ensure that the value is not an empty space. Esp useful when having for example "Adeel       ni     dd"
        {
            // then process it:
            vWords.push_back(sWord);
        }

        // Now, IMMEDIATELY after processing, erase from index 0 to and includding the processed word PLUS the delimiter that comes after it:
        DataLine.erase(0, pos + delimiter.length());
    }

    // Now, there comes a point where after keeping on erasing and erasing
    // the DataLine string will contain only one word where it is the NORMAL & EXPECTED not to have any delimter entailing it
    //this means that while condition rturns false (as no delimiter is found) resulting in the last word
    //not stored in sWord variable so that it could be processed.
    // to overcome this issue:
    if (DataLine != "")   // as long as the last word is not some empty space(s)
    {
        // then simply, just process it right away.
        vWords.push_back(DataLine);
    }

    return vWords;
}




void InitializeStructureVariable(stUserInfo& UserInfo, const vector<string>& vWords)  // pass by reference since it's a procedure used to initialize the variable in main()
{
    UserInfo.AccountNumber = vWords[0];
    UserInfo.PinCode = vWords[1];
    UserInfo.name = vWords[2];
    UserInfo.PhoneNumber = vWords[3];
    UserInfo.AccountBalance = stod(vWords[4]);  // convert string to double.
}

void PrintClientRecord(const stUserInfo& UserInfo)
{
    cout << "The following is the extracted client record:\n\n";
    cout << "Account Number: " << UserInfo.AccountNumber << endl;
    cout << "Pin Code      : " << UserInfo.PinCode << endl;
    cout << "Name          : " << UserInfo.name << endl;
    cout << "Phone         : " << UserInfo.PhoneNumber << endl;
    cout << "Account Balance: " << UserInfo.AccountBalance << endl;
}


int main()
{
    string delimiter = "#//#";  // line written when it was needed.
    string DataLine = "A150#//#1234#//#Mohammed Abu-Hadhoud#//#079999#//#5270.000000";

    // split based on the delimiter, placing each data in a vector as a first step.
    // later, iterate through the vector using Ranged for-loop
    // where the varaible that holds the value of each element(data piece) is made the value of the member variables.

    vector<string> vWords = SplitStringIntoVector(DataLine, delimiter);
    /*                    |
     //                   |-->  // added at the very end, after finishing typing the "return" keyword of the implementing function.

                          // The vector variable 'vWords' is now initialized with elements (the pieces of data existing in the Data line).


    stUserInfo UserInfo;
    InitializeStructureVariable(UserInfo, vWords);  // initialize the member variables inside the structure.

    // The structure user-defined data t\
    //ype variable 'UserInfo' has been initialized with member variables
    // each containing a data piece from the provided data line

    PrintClientRecord(UserInfo);

    return 0;
}


*/