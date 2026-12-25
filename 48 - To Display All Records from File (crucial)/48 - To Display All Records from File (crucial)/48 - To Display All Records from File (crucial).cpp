
#include <iostream>
#include <iomanip>  // to user setw()
#include <vector>  // inevitable for using vectors.
#include <string>   // for using getline()
#include <fstream>   // to acess all the methods inside the fstream class.
using namespace std;

// Pre-requisite: Understand the previous Mental Model "48 -Mental Model-Load Data From File To Vector"

/*
 Problem #48

 Write a program to read clients file and show them on the
 screen as follows:

                    Client List (3) Client(s).

 |Account Number  | Pin Code | Client Name            | Phone     | Balance |
 |----------------|----------|------------------------|-----------|---------|
 | A150           | 1234     | Mohammed Abu-Hadhoud   | 093938838 | 9000    |
 | A151           | 1234     | Ali Maher              | 9349939   | 15000   |
 | A152           | 1234     | Fadi Jamil             | 9383838   | 1000    |



 Note: "client.txt" already exists and is populated with the following data lines:

 145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//50000.600000
 65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000
 6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000


*/


struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string ClientName;
    string PhoneNumber;
    double Balance;
};
//so far, only a structure user-defined data type has been created and nothing more.
// the enxt natural step, is creating a variable of this structure user-defined data type.
//
// But thwe main questions is - where to create this variable ?
// - If it's going to be initialized directly, then do this inside main()
// - If it's going to be initialized via reading user input, then do this inside a reading fucntion of the structre user-defined data type
//   that returns this variable.
//
// But it's NEITHER of these two because the initialization already occurred inside the file.
// this mean, continue to code normally and such step will cme naturally.


const string FileName = "client.txt";

vector<string> SplitStringIntoVector(string line, const string &delimiter)  // passing by value as we'll be continuingly erasing from the string
{ 

    vector<string> vWords;

    short pos = 0; // goes hand in hand with the delimiter.
    string sWord; // goes hand in hand with the delimiter.

    while ((pos = line.find(delimiter)) != string::npos) // returns true if the index of the delimiter is found (= if delimiter is found)
    {
        // then in this case take a substring from index 0 and including the word WITHOUT the delimiter that entrails it.
        sWord = line.substr(0, pos);

        // Now, we'll need to process it.
        if (sWord != "") // as long as it is an ACTUAL word
        {
            vWords.push_back(sWord);
        }

        // IMMEDIATELY after processing is finished - delete from index 0 and including the processed word plus the delimiter entrailing it:
        line.erase(0, pos + delimiter.length());
    }

    // now , we'll keep on erasing to the point where only one word is left inside the 'line 'variable
    // that is not normally followed by a delimiter.
    // this means that the while statement will evaluate to false, and this last word will not be stored into sWord for processing for getting added to the vector.
    // to overcome this:

    if (line != "")  // as long as line contains the one last ACTUAL WORD
    {
        vWords.push_back(line);
    }

    return vWords;
}



stClientInfo CreateRecord(const vector<string>& vWords)   // pass by constant reference.
{
    stClientInfo ClientInfo; // finally we reached here (the next antural step of creating a variable of the structure user-defined data type).

    ClientInfo.AccountNumber = vWords[0];
    ClientInfo.PinCode = vWords[1];
    ClientInfo.ClientName = vWords[2];
    ClientInfo.PhoneNumber = vWords[3];
    ClientInfo.Balance = stod(vWords[4]);    // since balance is 'double', if you store a string value to it, then a weird value is stored in Balance (the result of implicit conversion).

    return ClientInfo;
}


// a reminder (what a data line is): 
//145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//50000.600000
stClientInfo ConvertDataLineToRecord(const string& line, string delimiter = "//#//") // notice the optional parameter as //#// delimiter is what's expected.
{
    vector<string> vWords = SplitStringIntoVector(line, delimiter);

    return CreateRecord(vWords);
}


vector<stClientInfo> LoadDataLinesFromFileToVector(const string& FileName)   // pass by constant reference.
{
    vector<stClientInfo> vClientRecords;   // what's returned.
    //stClientInfo ClientInfo;    // added later when it was needed. // commented out (added by the instructor below. Both ways work).

    fstream file;
    file.open(FileName, ios::in);  // open the file 'client.txt' in reading-mode.

    if (file.is_open())  // a rountine to check that the file is already open before proceeding forward
    {
        string line;   // you'll ALWAYS have this.
        stClientInfo ClientInfo;    // added later when it was needed.

        while (getline(file, line))   // 'file' object as 1st argument in a must (has the current internal state of the file being open)
        {
            ClientInfo = ConvertDataLineToRecord(line);
            vClientRecords.push_back(ClientInfo);
        }

        file.close(); // ALWAYS immediately close the file after finishing reading/writing.

    }

    return vClientRecords;
}



string tab(const short& NumberOfTabs)
{
    string SumTabs;  // what's returned.

    for (short i = 1; i <= NumberOfTabs; i++)
    {
        SumTabs = SumTabs + "\t";
    }

    return SumTabs;
}


void PrintClientRecord(const stClientInfo& ClientRecord) // pass by constant reference.
{
    cout << "|" << left << setw(16) << ClientRecord.AccountNumber;
    cout << "| " << ClientRecord.PinCode;
    cout << "     | " << left << setw(35) << ClientRecord.ClientName;
    cout << "| " << left << setw(16) << ClientRecord.PhoneNumber;
    cout << "| " << left << setw(14) << ClientRecord.Balance << "|" << endl;
 
}


void PrintTableContent(const vector<stClientInfo>& vClientRecords) // pass by constant reference
{

    for (const stClientInfo &ClientRecord : vClientRecords)
    {
        PrintClientRecord(ClientRecord);
    }
        

    /*
      for (short i = 0; i < vClientRecords.size(); i++)
    {
        cout << "|" << left << setw(16) << vClientRecords[i].AccountNumber << "| " << vClientRecords[i].PinCode << "     | " << left << setw(35) << vClientRecords[i].ClientName << "| " << left << setw(16) << vClientRecords[i].PhoneNumber << "| " << left << setw(14) << vClientRecords[i].Balance << "|" << endl;
    }
    */
   
}

void PrintHeader(const vector<stClientInfo>& vClientRecords)  // pass by constant reference

{
    cout << tab(4) << "Client List (" << vClientRecords.size() << ") Client(s). \n\n";
    cout << "|" << left << setw(16) << "Account Number";
    cout << "| " << "Pin Code";
    cout << " | " << left << setw(35) << "Client Name";
    cout << "| " << left << setw(16) << "Phone";
    cout << "| " << left << setw(14) << "Balance";
    cout << "|" << endl;
    cout << left << "----------------------------------------------------------------------------------------------------\n";
}



void PrintAllClientsInfo(const vector<stClientInfo>& vClientRecords)  // pass by constant reference.
{
    PrintHeader(vClientRecords);
    PrintTableContent(vClientRecords);
}


int main()
{

    vector<stClientInfo> vClientRecords = LoadDataLinesFromFileToVector(FileName); // only pass the txt file name.
    /*                               |
                                     |---> // added at the very end, after finishing typing the "return" keyword of the implementing function.*/

                                     // The vector variable 'vClientRecords' is now initialized with recordS (each record representing the client's info).

    PrintAllClientsInfo(vClientRecords);

    return 0;
}


