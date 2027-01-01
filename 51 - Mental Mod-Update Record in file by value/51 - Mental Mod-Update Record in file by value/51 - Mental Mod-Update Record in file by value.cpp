#include <iostream>
using namespace std;

////////////////////////////////// MENTAL MODEL: UpdateClientRecordDataLineInFileByUniqueIdentifier() ////////////////////////////////////////////////

/*
   Invaluable reminder / Pre-requisite:

   #1:***********************************************************************************************

   - A record is a variable of the structure user-defined data type that has access to all member variables.

   - A vector could be of a string, integer, short, double, char, structure user-defined data type.

   - If a vector is of a structure user-defined data type, then it contains variables of the structure user-defined
     data type = It contains records.


   #2:***********************************************************************************************

   - A file contains datalines.

   - A dataline could be:

     A- A "record dataline" with the format:

     145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000

     = MemberVariable//#//MemberVariable//#//MemberVariable//#//MemberVariable...etc.

     B- Or simply a "DataLine" if it's a "non-record" dataline:
        anything else such as passwords, pin codes, names, account numbers, etc., etc.

   ==============================================================================================================================


   ******************************************* Now the MENTAL MODEL: UpdateClientRecordDataLineInFileByUniqueIdentifier() **********************************************
   
   Pre-requisite: "48 - Mental Model-Load DataLin from File to Vec.cpp" under this repo."
  
   Grasp the following:


   1. The actual updating is done in two steps:

      - UpdateClientRecordInVector():
        Finds the target record inside the vector and updates its member variables
        using the new values entered by the user.

      - SaveVectorElementstoFile():
        Rewrites the file, SAVING ALL records, including the updated record.


   2. Usually followed by refreshing the vector to reflect the updated file:

      vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);

      May NOT be REQUIRED in some programs, but useful if the program continues.
      Nevertheless, just include it.


   3. The name of the utility should be:

      UpdateClientRecordDataLineInFileByUniqueIdentifier()  


   5. When you hear the term "update record"

      then we should assume

      = Update Record dataline IN FILE by unique identifier.

      This unique identifier has to be a member variable.

      Given that you have a .txt file already existing in your system:

      clients.txt

      145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000
      65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000
      6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000

      // Each line is:

      MemberVariable//#//MemberVariable//#//MemberVariable//#//MemberVariable//#//MemberVariable



   5- PLUS here is a VERY BROAD structure for this mental model.  */

   /*************************************************** VERY BROAD structure for this mental model *****************************************/

   /*
Where the MAIN POINT is to show you that for:

UpdateClientRecordDataLineInFileByUniqueIdentifier()

1 - The arguments are naturally understood :

-1st argument : The Unique identifier(for example, Account Number, or name, or phone number, etc.).

- 2nd argument : The vector containing the records
(= the variables of the structure user - defined data type that has access to member variables).

2 - It's INSIDE THE IMPLEMENTATION where we look for the account number (unique identifier), for example,
where if it's found, then we do the updating of the record dataline in the file.
*/


// You could have enum creation step; who knows.

enum enYesOrNo { Yes = 'Y', yes = 'y', No = 'N', no = 'n' };

struct stClientInfo
{
    string AccountNumber;
    string PinCode;
    string name;
    string PhoneNumber;
    double balance;

    // NO MarkForDelete flag is needed when updating records.
};


// VERY BROAD STRUCTURE (conceptual pseudocode)

void UpdateClientRecordDataLineInFileByUniqueIdentifier(....)
{
    // Maybe some lines of code.

    if (IsAccountNumberFound(....))  // **** Searching for the unique identifier (Account Number)
        //      should be done INSIDE THIS UTILITY.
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

    string AccountNumber = ReadStringInRange("Please enter AccountNumber: ", MinCharacters, MaxCharacters);

    UpdateClientRecordDataLineInFileByUniqueIdentifier(AccountNumber, vRecordsClientInfo);
    // The unique identifier is the Account Number.

    return 0;
}


/*
   And this structure will lead you eventually to the utilities of:

   - UpdateClientRecordInVector();
   - SaveVectorElementstoFile();

   // Then refresh the "loaded datalines from the file to the vector":

   - vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);

   Even if it's not needed, as it's a positive practice in general,
   and in case, for example, you want to extend such a program in the future.


   ** CRUCIAL: The example for this Mental Model is:

      "51 - Update Client Record"  */