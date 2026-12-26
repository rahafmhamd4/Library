#include<iostream>
#include <string>
#include <cctype>
#include<iomanip>
using namespace std;
int surv_num;
int book_num=0 ;
void listBook( const int ID , const string title [ ] , int counts ) ;
void AddBook(int ID[ ], string title[ ], int state[ ], int &counts) ; 
void findbook(  const int ID [ ] , const string title [ ] , const int state [ ] , int counts );
void BorrowBook(const int ID[ ], int state[ ], int counts) ; 
void ReturnBook(const int ID[ ], int state[ ], int counts) ; 
void showSummary(const int state[ ], int counts ) ; 
int readNumber( );
void display(int ID[ ], string title[ ], int state[ ], int &counts );
int search(const int ID[ ], int counts, int ID_nu);
int main ( ){
    cout<<"\t\t\t < library Project >"<<endl;
    int ID [ 20 ];
    string title [ 20 ];
    int state [20 ] ;
    int counts = 0;

    do {      
      display( ID  , title , state , counts);
    }while(surv_num!=0);
}
int readNumber ( ){   
     int n;
     cin>>n;
     while (cin.fail ( ) || n<0)
     {
         cin.clear() ;           
         cin.ignore(1000, '\n');
         cout<<"Error, please enter a number : ";
         cin>>n;
     }
      return n;
}
void AddBook (int ID[ ], string title[ ], int state[ ], int &counts) {
    cout<<"Enter number of books ";
    book_num=readNumber( );
    int book=counts;
    if (book_num<1 || counts+book_num>20){
        cout<<"Invalid number, free places: "<<20-counts<<endl;
        return;
    }
    counts=counts+book_num;
    for ( ;book<counts;book++){
        cout<<"Enter ID for book "<<book+1<<" ";
        ID[book]=readNumber( );
        while (ID[book] == 0) {
    cout << "ID must be positive (>0), enter another ID: ";
    ID[book] = readNumber();
}
        for (int k=0;k<book;k++){
            if (ID[k]==ID[book]){
               cout<<"This ID is used, enter another ID ";
               ID[book]=readNumber( );
               k=-1;
            }
        }
        cout<<"Enter title for book "<<book+1<<" ";
        getline(cin>>ws,title[book]);
        state[book]=0;

    }
    cout<<"Added successfully!"<<endl;     
}

void listBook(const int ID[ ], const string title[ ], const int state[ ], int counts) {
      if (counts==0){
          cout<<"Library is empty"<<endl;
          return;
      }
      cout<<left;
      cout<<setw(15)<<"book ID"<<setw(15)<<"Book title"<<setw(15)<<"Book state"<<endl;
         
          for (int book=0;book<counts;book++){
             cout<<setw(15)<<ID[book]<<setw(15)<<title[book];
             if (state[book]==0)
                 cout<<"Available"<<endl;
            
             else
                  cout<<"Borrowed"<<endl;
          }
          cout<<"\nno more books\n"<<endl;
}
void findbook( const int ID[ ], const string title[ ], const int state[ ], int counts ) {
     if ( counts == 0 ) 
     {
             cout << " Library is empty !! There is no book to found , pleas entter anothe ID " << endl;
         return ;
     } 
 
     cout<<"book id :  "<<endl;
     int book_num = readNumber( ) ;
     bool isfound = false ;
     for ( int i = 0 ; i < counts ; i++ ){
      if ( book_num == ID[ i ] ) {
         cout << " ID : " << ID [ i ] <<endl;
         cout << " Tital : " << title [ i ] << endl;
         if ( state [ i ] == 0 )
             cout << " Status : Available " << endl;
        
         else 
             cout<<"Status : Not Available ( Borrowed )"<<endl;         
         isfound = true ;
         break ; 
      }
     }     
      if ( !isfound ){
           cout << " The book with this id : " <<book_num << " is not found ! " <<endl ;
      }
}
void BorrowBook(const int ID[], int state[], int counts) {
    cout << "Book ID: ";
    int id = readNumber();
    int index = search (ID, counts, id );

    if (index == -1) {
        cout << "Book not exist" << endl;
    } 
    else {
        int* statusPtr = &state[index];
        if (statusPtr != nullptr) {
            if (*statusPtr == 1) {
                cout << "Error: already borrowed" << endl;
            } 
            else {
                *statusPtr = 1;
                cout << "Borrowed successfuly" << endl;
                }
        }
 }
}

void ReturnBook(const int ID[ ], int state[ ], int counts) {
    cout << "Book ID: ";
    int id = readNumber();
    int index = search(ID, counts, id);

    if (index == -1) {
        cout << "Book not exist" << endl;
    } 
    else {
        int* statusPtr =  &state [index ];
        if (statusPtr != nullptr) {
            if (*statusPtr == 0) {
                cout << "Error: already available" << endl;
            } 
            else {
                *statusPtr = 0;
                cout << "Returned successfuly , Thank you > <" << endl;
            }
        }
    }
}
void showSummary(const int state[], int counts) 
{
     int  borrowed=0 ;
    const int* ptr = state ;

    for (int i = 0; i < counts; i++) {
        if (*(ptr + i) == 1) {
            borrowed++;
        }
    }
    int available = counts - borrowed;   
     cout<<"Total: "<<counts<<endl;
     cout<<"Available: "<< available <<endl;
     cout<<"Borrowed: "<<borrowed<<endl;
}
void display(int ID[ ], string title[ ], int state[],  int &counts) {
     cout<<"please Enter the number of serves that you want : "<<endl;
     cout <<"1)Add book\t\t2)list book\t\t3)Find book "<<endl;
     cout<<"4) Borrow book\t\t5)return a book\t\t6)show Summary\n0)To Exit "<<endl;
     surv_num=readNumber( );
     while(!(surv_num>=0&&surv_num<7)){
         cout<<"invalid , try again pleas!";
         surv_num=readNumber( );
     }
     if (surv_num==0){
         cout<<"Has a nice day";
         exit(0);
     }
     else if (surv_num == 1) {
        AddBook(ID, title, state, counts);
    }
    else if (surv_num == 2) {
        listBook(ID, title, state, counts);
    }
    else if (surv_num == 3) {
        findbook(ID, title, state, counts);
    }
    else if (surv_num == 4) {
        BorrowBook(ID, state, counts);
    }
    else if (surv_num == 5) {
        ReturnBook(ID, state, counts);
    }
    else if (surv_num == 6) {
        showSummary(state, counts); 
    }
}
int search(const int ID[ ], int counts, int ID_nu) {
    for (int i = 0; i < counts; i++) {
        if ( ID [ i ] == ID_nu ) {
            return i;
        }
    }
    return -1;
}
