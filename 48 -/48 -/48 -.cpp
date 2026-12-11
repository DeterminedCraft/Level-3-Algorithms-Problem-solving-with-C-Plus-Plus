
#include <iostream>
#include <vector>  // inevitable for using vectors.
#include <string>   // for using getline()
#include <fstream>   // to acess all the methods inside the fstream class.
using namespace std;


/*
 Problem #48

 Write a program to read clients file and show them on the
 screen as follows:

                    Client List (3) Client(s).

 | Account Number | Pin Code |      Client Name       |   Phone   | Balance |
 |----------------|----------|------------------------|-----------|---------|
 | A150           | 1234     | Mohammed Abu-Hadhoud   | 093938838 | 9000    |
 | A151           | 1234     | Ali Maher              | 9349939   | 15000   |
 | A152           | 1234     | Fadi Jamil             | 9383838   | 1000    |


*/




struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string ClientName;
    string PhoneNumber;
    double balance;
};



vector<string> SplitStringIntoVector(string line, string delimiter) //pass by value as we're going to use the .erase() method on the string.
{
    vector<string> vWords;  // what's returned.

    short pos = 0;  // goes hand in hand with the delimiter.
    string sWord;    // goes hand in hand with the delimiter.

    while ((pos = line.find(delimiter)) != string::npos)   // if pos stores the index of the delimiter ( = if the delimiter is found)
    {
        // then take a substring from index 0 and including the word WITHOUT the delimiter:
        sWord = line.substr(0, pos);

        if (sWord != "") // and as long as this stored word is NOT an empty space(s). (useful for scenarios when, for example, you have  string line = "Adam       luna           eyy").
        {
            // now, IMMEDIATELY process the stored word:
            vWords.push_back(sWord);

            // Now, erase the processed word PLUS the delimiter that comes after it:
            line.erase(0, pos + delimiter.length());
        }
       
    }

    // Now, we'll keep on erasing to the point that the string 'line' ONLY contains the one last word
    // which is normally NOT FOLLOWED by the delimiter.
    // This means that the while condition will evaluate to false and that this last word will not be saved into the sWord variable.
    // to overcome this issue:

    if (line != "")   // as long as this last word is not an empty space(s)
    {
        vWords.push_back(line);    // process it immediately 
    }

    return vWords;
}




stClientInfo ConvertDataLineToRecord(const string &line, vector<string> &vWords,  stClientInfo &ClientInfo,    string delimiter = "//#//")
{
     vWords = SplitStringIntoVector(line, delimiter);

    

    ClientInfo.AccountNumber = vWords[0];
    ClientInfo.PinCode = vWords[1];
    ClientInfo.ClientName = vWords[2];
    ClientInfo.PhoneNumber = vWords[3];
    ClientInfo.balance = stod(vWords[4]);

    // the structure user-defined data type "ClientInfo" is now initialized with a single record (everytime this procedure executes, a new record is added).
    return ClientInfo;   // retrun the structure FILLED WITH 
}




string tab(const short & NumberOfTabs)
{
    string TotalTabs;
 
    for (short i = 0; i < NumberOfTabs; i++)
    {
        TotalTabs =+ "\t";
    }

    return TotalTabs;
}




void PrintHeader()
{
    cout << tab(5) << "Client List (3) Client(s)." << endl << endl;
}


void PrintClientsInfo(const stClientInfo& ClientInfo)
{
    PrintHeader();
    cout << ClientInfo.
}


void ReadDataFromFile(const string& FileName)   // pass by constant reference.
{
    vector<string> vWords; // added when it was needed.
    stClientInfo ClientInfo;// added when it was needed.

    fstream file;

    file.open(FileName, ios::in);  // open the txt file in reading mode

    if (file.is_open())   // a procedure
    {
        string line;

        while (getline(file, line))
        {
            // before we used to print out each line to the screen
            stClientInfo ClientInfo = ConvertDataLineToRecord(line, vWords, ClientInfo);
        }
        // immediately close the file when you finish reading
        file.close();

        PrintClientsInfo(ClientInfo);
    }

}



int main()
{
    ReadDataFromFile("client.txt");



    
    return 0;
}


