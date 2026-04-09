/*
This program performs closed hashing or open addressing
using linear probing as collision resolution

Operations:
1. Insert
2. Search
3. Print


Name : Byron Cholo
Date : 4/08/2025

*/

#include <iostream>
using namespace std;

//Key = string
// info = value of key
// type definitions
typedef string itemType;
typedef int infoType;
const infoType infoNIL = -1;


class Dict{
  private:
  struct node{
    itemType key;
    infoType info;
    node() {key = " "; info = infoNIL;}
  };

  node* a; // hash table array
  int M; // table size

  int hash(const itemType& v);

  public: 
    // constructor
    Dict(int sz)
    {
      M = sz;
      a = new node[M];
    }
    // destructor
    ~Dict(){
      delete [] a;
    }

    int search(itemType key);
    void insert(itemType key, infoType info);
    void print();
};
// Hash function
int Dict::hash(const itemType& v){
  int sum = 0;
  for (char c :v)
    sum += c;
  return sum % M;
}


int Dict:: search(itemType key){
  int x = hash(key);
  int start = x;
  while (a[x].info != infoNIL){
    if (a[x].key == key)
      return x;
    x = (x+1)%M;
    if (x == start)
      break;
  }
  return -1;
}

void Dict::insert(itemType key, infoType info){
  int x = hash(key);

  while (a[x].info != infoNIL){
    x = (x+1)%M;
  }
  a[x].key = key;
  a[x].info = info;
  }

  void Dict::print(){
    cout << "Hash Table" << endl;
    for (int i = 0; i < M; i++){
      cout << i <<": ";
      if (a[i].info == infoNIL)
          cout << "[NIL]";
      else
        cout << "("<<a[i].key << "," << a[i].info << ")";
      cout << endl;
    }
  }







// driver program
int main(){
  Dict d(10);

  d.insert("IN", 100);
  d.insert("THE", 200);
  d.insert("DESERT", 300);
  d.insert("I", 400);
  d.insert("SAW", 500);
  d.insert("A", 600);
  d.insert("CREATURE", 700);
  d.insert("NAKED", 800);
  d.insert("BESTIAL", 900);

  //d.print();

  // search

  cout << "Search for: CREATURE" << endl;
  int posFound = d.search("CREATURE");
  if (posFound == -1)
    cout << "Not found" << endl;
  else
    cout << "Found at position: " << posFound << endl;




  return 0;
}