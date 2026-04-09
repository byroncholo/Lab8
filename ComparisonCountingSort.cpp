
/*
This program sorts an array in increasing order using comparison counting sort. 
This algorithm uses a novelty way of sorting element in an array.
Name: Byron Cholo
Date: 4/08/2025


*/

#include <iostream>
#include <vector>
using namespace std;


// Counting sort Algo
vector<int> ComparisonCountingSort(const vector<int>& A){
  // determine the size of the given array
  int size = A.size();

  // Create a new array to store the counts of each element and initialize the count array with 0;
  vector<int> count(size, 0);
  // 
  vector<int> S(size);

  for (int i = 0; i < size -1; i++){
    for (int j = i+1; j < size; j++){
      if (A[i] < A[j]){
        count[j]++;
      }
      else
        count[i]++;
    }
  }
  // fill S with with the ordered elements
  for (int i = 0; i < size; i++){
    S[count[i]] = A[i];
    }

  return S;
  };


int main(){
  vector<int> A= {62,10, 1, 96, 27, 31, 0};

  cout << "Before sorting: " << endl;
  for (int i = 0; i < A.size(); i++){
    cout << A[i] << " ";
  }
  cout << endl;

  auto S = ComparisonCountingSort(A);

  cout << " After sorting: " << endl;
  for (int i = 0; i < S.size(); i++){
    cout << S[i] << " ";
  }
  cout << endl;
  return 0;
}


