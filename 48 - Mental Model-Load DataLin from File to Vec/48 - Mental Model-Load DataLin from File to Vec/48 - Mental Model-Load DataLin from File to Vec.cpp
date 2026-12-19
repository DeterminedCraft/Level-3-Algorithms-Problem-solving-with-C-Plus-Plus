
#include <iostream>
using namespace std;

// pre-requisite: ALL the mental models under this repo to be comprehended well before delving into this one.

/*  A very CRUCIAL MENTAL MODEL: ReadDataLinesFromFileToVector()

    In real-time one'd have a txt file (of any name) filled with data lines such as:

 ┌──────────────────────────────────────────────────────────────────────────────┐
 │ clients.txt                                                                  │
 ├──────────────────────────────────────────────────────────────────────────────┤
 │                                                                              │
 │ 145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000           │
 │ 65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000              │
 │ 6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000          │
 │                                                                              │
 └──────────────────────────────────────────────────────────────────────────────┘

  The natural instinct/ next move
  is to "load the data lines" from the file and to the vector.
  So that the vector will contain 3 records ✅

  where then one could move forward in coding to fullfill the requirment. ✅✅✅


  This is achieved with:


  LoadDataLinesFromFileToVector(FileName)  // ONLY pass file name as argument.

 // In the implementation, declare a vector variable (what's returned) of the structure user-defined data type.




  The implementation:  (Start examing line by line below - DON'T start from main() in here):
  ------------------

   const string FileName = "client.text";  // is globally declared.


  vector<stClientInfo> LoadDataLinesFromFileToVector(const string &FileName) // **ONLY name of the file is the parameter //pass by constant reference as it's just the name of the file.
  {

   vector<stClientInfo> vClientRecords; // what's returned.

   stClientInfo ClientInfo; // was added later at the moment it was needed.

   fstream file;

   file.open(FileName, ios::in)   // open the file "Client.txt" in reading mode ONLY

   if(file.is_open())  //  a standard step in ensuring that the file is open before proceeding further with write/read operations.
 {

    string line;  // will be used to store each individual line in the file before IMMEDIATELY processing it.

    while( getline(file, line))  // 'file' object is needed as it CURRENTLY has the internal state of the file being open  // if a line is found, then store it in 'line'
     {
      ClientInfo = ConvertDataLineToRecord(line);

      vClientRecords.push_back(ClientInfo);
     }
   file.close();  // close athe file as soon as you're done reading/writing.


 }

 return vClientRecords;

 }



 // 👇👇 Here is main():


 int main()
 {

   vector<stClientInfo>  vClientRecords = LoadDataLinesFromFileToVector(FileName)  // ONLY pass file name as argument.
/*                            |
                              |--->  // added at the very end, after finishing typing the "return" keyword of the implementing function.

 // The vector variable 'vClientRecords' is now initialized with records.


    // **  CONTINUE coding here depending on what the problem is...


 return 0;

 }  */



 // Now start examing the code, from main() and all the way up.

// A practice to this mental model is the next file "48 - To Display All Clients(Records) from File(crucial)". But if you understand
// this mental model, then the enxt example is easy Nothing new under the sun).



// NOTE: December 19th, 2026
// Here is an update to the mental model, see how you could finalize this file (or not=
// according to it (the below notes were  formulated during the solving of the example 49- CRUCIAL Find Client By Account Number)

/* 
the first instinct is to "load these datalines from file and to vector
where each line represents a record(minus the delimiter off course) in the vector.

This is done using LoadDataLinesFromFileToVector()
But first, start by coding the structure portion of the code
(with the additional note that, since the values of the member variables are already given in the file,
    then you neither declare the structure user - defined data type inside main(), nor in a reading function of the structure user - defined data type
    that returns such variable.
    therefore, you continue to code 'normally' and the time will 'naturally' come where you declare a variable odf the structure user - defined data type.
    * /

    */






