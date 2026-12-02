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
	 return matrix_init(addMatrix(arr,rhs.arr));
	}

	matrix_init operator* (const matrix_init rhs)
	{
	return matrix_init(multiplyMatrix(arr,rhs.arr));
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

struct LRUCache {
		public:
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

class vccHash1(){
	size_t operator() (const vcc p) const
	{
		int pow = 1;unsigned int starter = 0;
		for(int i=0;i<p.size();i++){
			starter = starter+p[i][i]*pow;
			pow = pow*10;
		}
			return hash<int>()(starter);
	}


}
//Linear algebra
vector<double> getX(vcc A, vector<double> B,LRUCache& cache);
vector<double> getX(vcc A, vector<double> B);



#endif
