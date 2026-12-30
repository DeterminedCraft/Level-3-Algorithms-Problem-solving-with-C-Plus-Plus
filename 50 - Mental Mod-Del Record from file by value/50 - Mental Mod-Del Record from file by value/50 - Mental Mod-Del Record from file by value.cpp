
#include <iostream>
using namespace std;

//////////////////////////////////  MENTAL MODEL: DELETING RECORDS FROM A FILE////////////////////////////////////////////////


/*  Pre-requisite: 
* 
   #1:********************************

   -A record is a variable of the structure user-defined data type that has access to all member variables.

   -A vector could be of a string, integer, short, double, char, structure user-defined data type.

   -If a vector is of a structure user-defined data type, then it contains variables of the structure user-defined
    data types = It contains records.


   #2:********************************

 - a file contains datalines.

 - a dataline could be 

   A- a "record dataline" with the format:

   145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000 =  MemberVariable//#//MemberVariable//#//MemberVariable//#//MemberVariable...etc

   B- or a "non-record" dataline: anything else such as passwords, pin codes, names, account numbers, etc.
   ==============================================================================================================================

 /*
   ******************************************* Now the MENTAL MODEL: DELETING RECORDS FROM A FILE******************************************************

    1. If you're writing a program in which record(s) will be deleted,
       one approach is to add a flag member variable to the structure:

       bool MarkForDelete = false;

    2. The actual deletion is done in two steps:

       - MarkRecordForDeletion():
         Sets the target record's MarkForDelete flag to true.

       - SaveVectorElementsToFile():
         Rewrites the file, saving ONLY records whose flag is false.

    3. Usually followed by refreshing the vector to reflect the updated file:

       vRecordsClientInfo = LoadDataLinesFromFileToVector(FileName);

       NOT REQUIRED in the current program, but useful if the program continues.

       
    4. The example on this Mnetal Model is the next example "
*/