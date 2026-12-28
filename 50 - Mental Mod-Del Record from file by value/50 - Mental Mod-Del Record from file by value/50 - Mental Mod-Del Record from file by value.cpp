
#include <iostream>
using namespace std;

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

 - DeleteFileRecordByIdentifier() ✅     obviously refers to deleting the record dataline.  
  

  I will give the implementation directly as not to bore you: */



// quick note:  
// 
//  it seems that when we delete from the file, we have to update the medium vector ( what's returned initially by LoadDateLinesFromFileTovector)
// 
// 1- In SaveVectorElementsToFile   Correct how the params are passed (by reference vs by value).

  bool DeleteFileRecordByIdentifier((string AccountNumber, vector<stClientInfo>& vRecordsClients) 
  {                             //1st argument: identifier  
                                //2nd argument: what LoadDataLinesFromFileToVector() returns which is the step of   قبل حتى طأطأ و السلام عليكم

    stClientInfo FoundRecordClientInfo; // added later needed as IsRecordWithAccountNumberFound() must return 2 thing: Boolean AND which record // passed to the method and paramter passed by reference.
    char Answer = 'n';

   if (IsRecordWithAccountNumberFound(AccountNumber, vRecordsClients, FoundRecordClientInfo))
   {

    PrintClientCard(FoundRecordClientInfo);

    cout << "\n\nAre you sure you want delete this client? y/n ? ";
    cin >> Answer;
    if (Answer == 'y' || Answer == 'Y')
    {
 
     MarkClientForDeleteByAccountNumber(AccountNumber,vRecordsClients);   // X implementation is below

     SaveVectorElementsToFile(FileName, vRecordsClients);                // Y implementation is below


    //Refresh Clients
     vRecordsClients = LoadDataLinesFromFileToVector(ClientsFileName);
     cout << "\n\nClient Deleted Successfully.";

     return true;
    }

   }

else
 {
 cout << "\nClient with Account Number (" << AccountNumber<< ") is Not Found!";

 return false;
  


 // X Implementation://///////////////////////////////////////////////////////////////////////////////
 bool MarkClientForDeleteByAccountNumber(string AccountNumber, vector <sClient>&vClients)  
 { // why not a procedure ?. I think one could. The point is to exist the function as soon as the flag is changed to true.
     for (sClient& C : vClients)
     {
         if (C.AccountNumber == AccountNumber)
         {
             C.MarkForDelete = true;
             return true;
         }
     }
     return false;
 }
 

 // Y Implementation:///////////////////////////////////////////////////////////////////////////////
 vector <sClient> SaveVectorElementsToFile(string FileName, vector<stClientInfo>& vRecordsClients)
 {
     fstream MyFile;

     MyFile.open(FileName, ios::out);//overwrite

     string DataLine;  // added when it was needed.

     if (MyFile.is_open())
     {
         for (sClient C : vRecordsClients)
         {
             if (C.MarkForDelete == false)
             {
                 //we only write records that are not marked for delete.
                 
                 DataLine = ConvertRecordToDataLine(C);
                 MyFile << DataLine << endl;
             }
         }
         MyFile.close();
     }
     return vRecordsClients;
 }




/* Mental Model:  DeleteFileRecordByIdentifier() 
   
   Example: Deleting a record FROM FILE by Account Number or Pin Code or etc. */
   

                     

/* Elaboration:

 Assume that you have a.txt file already existing in your system :

 ┌──────────────────────────────────────────────────────────────────────────────┐
 │ clients.txt                                                                  │
 ├──────────────────────────────────────────────────────────────────────────────┤
 │                                                                              │
 │ 145A//#//1234//#//Ahmad El-Aina//#//514-707-1244//#//250000.600000           │
 │ 65A3//#//5711//#//Ada Nissan//#//519-744-3298//#//189345.000000              │
 │ 6T1//#//6711//#//Mohammad Hadhood//#//521-890-4399//#//45000.000000          │
 │                                                                              │
 └──────────────────────────────────────────────────────────────────────────────┘

 And that you want to delete client FROM FILE by AccountNumber :


 ***Example 1:                                               ***Example 2:

    Please enter AccountNumber ? : 6T1                          Please enter AccountNumber ? B33

    The following are the client details :                      Client with Account Number(B33) Not Found!

    Account Number : 6T1
    Pin Code : 6711
    Name : Mohammed Abu - Hadhoud
    Phone : 521 - 890 - 4399
    Account Balance : 45000.000000

    Are you sure you want delete this client ? y / n ? y

    Client Deleted Successfully.  // and then the program terminates.                                          */

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*  Here is the Mental model :

   #1:
      Regardless of what the problem is, we've a .txt file.
     So, the first instinct is to "load the data lines from the file and to the vector"
     so that the vector will contain 3 records.
     Where each record is represented by the dataline (minus the delimiter off course).

     This is done with LoadDataLinesFromFileToVector()
     but before that, a structure user-defined data type is to be created 
     where the next natural step of declaring a variable of it is NEITHER done inside main() NOR inside a reading function of the structure user-defined
     data type that returns this variable (just keep on coding and such step will pop up naturally).



     #2: 
        A- You mark the record for deletion:
        Inside the structure user-defined data type creation step, create the member variable:

        bool MarkForDelete = false.

        B- Call DeleteRecordFromFileByUniqueAttribute(AccountNumber, vRecordstClientInfos) 
           // 1st argument: the unique attribute the reading function returns 
           // 2nd argument: what LoadDataLinesFromFileToVector() returns.

           where its implementation contains: - MarkRecordForDeleteByUniqueAttribute(AccountNumber, vRecordstClientInfos) 
                                                 // by iterating through the records in vector.
                                              
                                              - WriteDataToFile():
                                                 Iterating through the vector 
                                                 where for each record with 'MarkForDelete = false',
                                                 you CovertRecordToDataLine() and immediately write it to file.



                                                           
            
            /*/////////////////////////  Here is the MAIN() structure: //////////////////////////
             
             
             int main()
             {

              vector <stClientInfo> vRecordsClients = LoadDataLineFromFileToVector(ClientsFileName);
/*                                |
                                  |------->  // added at the very end, after writing the "return" keyword of the implementing function. */

              // The vector variable "vRecordsClients" is now initialized with records (each record is the dataline in file minus the delimiter off course).

              string AccountNumber = ReadAccountNumber("Please enter AccountNumber ?");
              /*                             |
                                             |------->  // added at the very end, after writing the "return" keyword of the implementing function. */
              

              DeleteClientByAccountNumber(AccountNumber, vRecordsClients);
              
              
              return 0;
             }
            








