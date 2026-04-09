
/*

This program swaps the values of two numeric variables 
Name : Byron Cholo
Date : 4/08/2025

*/

#include <iostream>
using namespace std;


struct Data{
  int a;
  int b;
};

Data swap(int a, int b){
  a = a + b;
  b = a - b;
  a = a - b;

  return {a,b};
};


int main(){
  int a = 7;
  int b = 9;
  Data number;

  cout << "Before swapping: " << endl;

  cout << "a = " << a << endl;
  cout << "b = " << b << endl;

  number = swap(a,b);

  cout << "After swapping: " << endl;

  cout << "a = " << number.a << endl;
  cout << "b = " << number.b << endl;

  return 0;
}