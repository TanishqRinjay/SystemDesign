#include<bits/stdc++.h>
using namespace std;

class SortStrategy{
    public:
        virtual void sort(vector<int> &arr) = 0;
};

class BubbleSort : public SortStrategy{
    public:
        void sort(vector<int> & arr){
            // bubble sort logic
            cout<<"Sorted via bubble sort"<<endl;
        }
};

class QuickSort : public SortStrategy{
    public:
        void sort(vector<int> & arr){
            // quick sort logic
            cout<<"Sorted via quick sort"<<endl;
        }
};

class SortContext{
    SortStrategy * strategy;
    public:
        void setStrategy(SortStrategy* strategy){
            this->strategy = strategy;
        }
        void executeStrategy(vector<int> &arr){
            strategy->sort(arr);
        }
};

int main(){
    vector<int> arr= {2, 3, 1, 0, 5};
    BubbleSort* bubbleSort = new BubbleSort();
    QuickSort* quickSort = new QuickSort();
    
    SortContext* sortContext = new SortContext();
    sortContext->setStrategy(bubbleSort);
    sortContext->executeStrategy(arr);
    sortContext->setStrategy(quickSort);
    sortContext->executeStrategy(arr);
    
}