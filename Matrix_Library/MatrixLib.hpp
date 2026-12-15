#ifndef MATRIXLIB_H
#define MATRILIB_H

#include <iostream>
#include <vector>
#include <unordered_map>


using namespace std;
using vcc =vector<vector<double>>;
//Matrix operations and COnvenience functions
	vcc addMatrix(vcc A,vcc B);
	vcc multiplyMatrix(vcc A,vcc B);	
	void addVector(vector<double>& A, vector<double> B);
	void multVector(vector<double>& A,vector<double> B);
	void multVector(vector<double>& A,double B);
	vcc getInternal(vcc A,string flag);

class matrix_init{
public:
	vcc arr ;
	//constructors
	matrix_init(int m,int n);
	matrix_init(vcc something);

   	//set functions
	void setMatrix(vcc name);
	void setRow(int i,vector<double> val);
	void setColumn(int i,vector<double> val);
	void setElement(int i,int j, double val); 



       //get functions
	vcc getMatrix();
	vector<double> getRow(int i);
	vector<double> getColumn(int i);
	double getElement(int i,int j);
	void display();

	//matrix operations
	matrix_init operator+ (const matrix_init rhs) 
	{
	if( (this->arr.size()!=rhs.arr.size()) || (this->arr[0].size()!=rhs.arr[0].size()) ){
	 vcc p ={{0}};
	 cout<<"Cannot add,matrices of different size, output is null matrix of 1x1\n";
	 return matrix_init(p);
	}
	else {return matrix_init(addMatrix(this->arr,rhs.arr));}
	}

	matrix_init operator* (const matrix_init rhs)
	{
	return matrix_init(multiplyMatrix(this->arr,rhs.arr));
	}

//Inverse
	void invert();
};


//LRU cache

struct Node {
		public:
	vcc val;
	vcc Lower;
	vcc Upper;
	Node* next;
	Node* prev;
	
	Node();
//	~Node(){cout<<"\033[31m"<<"Node destroyed  \n"<<"\033[0m";}
};


struct vccHash {
		public:
	size_t operator() (const vcc& yehcheez) const
	{
		size_t k = 0;   //k ko size_t only for overflow control
		for(int i=0;i<yehcheez.size();i++){
			std::hash<double> temp1; //hashing the double into size_t to keep the decimal
			k =k*17+(temp1.operator()(yehcheez[i][i])); 
		}
		return std::hash<size_t>{}(k);
		/*
		std::hash<size_t> temp2;
		return temp2(k); same as temp2.operator()(k)  */

	}
};

struct LRUCache {
		public:
	std::unordered_map<vcc , Node* , vccHash> Store;
	Node* Head  = new Node;
	Node* Tail = new Node;
	Node* wat_lev = Tail;

	bool itin(vcc key);
	LRUCache(int capacity);
	vcc getL(vcc key);
	vcc getU(vcc key);
	void put(vcc key,vcc low, vcc up);
//	~LRUCache(){cout<<"\033[31m"<<"\n\n I will end you (LRU destructor)"<<"\033[0m"<<endl;}

};

//Linear algebra
vector<double> getX(vcc A, vector<double> B,LRUCache& cache);
vector<double> getX(vcc A, vector<double> B);



#endif
