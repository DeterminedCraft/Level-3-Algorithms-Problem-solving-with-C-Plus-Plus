
#include <iostream>
using namespace std;

//////////////////////////////////  MENTAL MODEL: DeleteRecordDataLineFromFileByUniqueIdentifier()  ////////////////////////////////////////////////


/*  Invaluable reminder /Pre-requisite: 
* 
   #1:***********************************************************************************************

   -A record is a variable of the structure user-defined data type that has access to all member variables.

   -A vector could be of a string, integer, short, double, char, structure user-defined data type.

   -If a vector is of a structure user-defined data type, then it contains variables of the structure user-defined
    data types = It contains records.


   #2:***********************************************************************************************

 - a file contains datalines.

 - a dataline could be:

   A- a "record dataline" with the format:

   145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000 =  MemberVariable//#//MemberVariable//#//MemberVariable//#//MemberVariable...etc

   B- or simply a "DataLine" if it's a "non-record" dataline: anything else such as passwords, pin codes, names, account numbers, etc., etc.
   ==============================================================================================================================



 /*
   ******************************************* Now the MENTAL MODEL: DeleteRecordDataLineFromFileByUniqueIdentifier()******************************************************
   
   Pre-requisite: "48 - Mental Model-Load DataLin from File to Vec.cpp" under this repo."

   Grasp the following:


    1. If you're writing a program in which record(s) will be deleted,
       one approach is to add a flag member variable to the structure:

       bool MarkForDelete = false;


    2. The actual deletion is done in two steps:

       - MarkRecordForDeletion():
         Sets the target record's MarkForDelete flag to true.

       - SaveVectorElementsToFile():
         Rewrites the file, SAVING ONLY records whose flag is false.


    3. Usually followed by refreshing the vector to reflect the updated file:

       vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);

       may NOT be REQUIRED in the some programs, but useful if the program continues. Nevertheless, just include it.


      
    4. The name of the utility should be:  DeleteRecordDataLinesFromFileByUniqueIdentifier()
    

   5. When you hear the term "delete record"
   
      then we should assume

     = Delete Record dataline FROM FILE by unique identifier ..This unique identifier has to be a member variable.

   given, that you have a .txt file already existing in your system:

  ┌──────────────────────────────────────────────────────────────────────────────┐
  │ file.txt                                                                     │
  ├──────────────────────────────────────────────────────────────────────────────┤
  │                                                                              │
  │ 145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000           │
  │ 65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000              │
  │ 6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000          │
  │                                                                              │
  └──────────────────────────────────────────────────────────────────────────────┘
  // Each line is:

  MemberVariable//#//MemberVariable//#//MemberVariable//#//MemberVariable//#//MemberVariable








// 5- PLUS here is a VERY BROAD structure for this mental model 
/***************************************************  VERY BROAD structure for this mental model *****************************************/

/* where the MAIN POINT is to show you that for: 
* 
   DeleteRecordDataLineFromFileByUniqueIdentifier()
   
   1- The arguments are naturally understood:

   - 1st argument: The Unique identifier (for example, Account Number, or name, or phone number, etc.).
   - 2nd argument: The vector containing the records (= the variables of the structure user-defined data type that has access to member variables).

   2- It's INSIDE THE IMPLEMENTATION where we look for the account number (unique identifier) for example
      where if it's founhd, then we do the deletion from the file */


// you could have enum creation step; who knows.
struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string name;
    string PhoneNumber;
    double AccountBalance;
    bool MarkForDelete = false;     // **** If record(s) will be deleted, then have this flag.
};

void DeleteRecordDataLineFromFileByUniqueIdentifier(....)
{
    // maybe some lines of code.

    if (IsAccountNumberFound(....)      // **** Searching for the unique identifier (Account Number) here should be done INSIDE THIS UNTILITY.
    {
       
    }
    else
    {
       
    }
}


int main()
{
    vector<stClientInfo> vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);

    size_t MinCharacters = 2;
    size_t MaxCharacters = 15;

    string AccountNumber = ReadAccountNumber("Please enter AccountNumber ?: ", MinCharacters, MaxCharacters);

    DeleteRecordDataLineFromFileByUniqueIdentifier(AccountNumber, vRecordsClientInfo); // The unique identifier is the Account Number.

    return 0;
}
/* and this structure will lead you eventually to the utilites of :

  - MarkRecordForDeletion();
  - SaveVectorElementsToFile();

  // then refresh the "loaded datalines from the file to the vector" :
     - vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);

     even if it's not needed as it's a positive practice in general, 
     and in case for example, you want to extend such program in the future.

     
    ** CRUCIAL: The example for this Mental Model is the next example  "50 - zDelete Client Record From File by Acc num.cpp"


/**********************************************************************************************************************************/
