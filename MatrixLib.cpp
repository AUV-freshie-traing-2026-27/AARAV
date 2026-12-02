#include "MatrixLib.hpp"

//arr[k][i] k changes row i changes column

//Constructors
matrix_init::matrix_init(int m,int n){arr.resize(m,vector<double>(n));
	cout<<"matrix size set "<<arr.size()<<"*"<<arr[0].size()<<endl;}
matrix_init::matrix_init(vcc something){arr.swap(something);}



//set Functions
void matrix_init::setMatrix(vcc name){arr.swap(name);}
void matrix_init::setRow(int i,vector<double> val){arr[i].swap(val);}
void matrix_init::setColumn(int i,vector<double> val){for(int k=0;k<arr.size();k++){arr[k][i]=val[k];}cout<<1;}
void matrix_init::setElement(int i,int j,double val){arr[i][j]=val;}


//get Functions	
vcc matrix_init::getMatrix(){return arr;}
vector<double> matrix_init::getRow(int i){return arr[i];}
vector<double> matrix_init::getColumn(int i){
	vector<double> p;
	for(int k=0;k<arr.size();k++){p.push_back(arr[k][i]);}
	return p;
	}
double matrix_init::getElement(int i,int j){return arr[i][j];}
void matrix_init::display(){

	for(int i=0;i<arr.size();i++){
		for(int j=0;j<arr[0].size();j++){
			cout<<arr[i][j]<<"\t";
		}
		cout<<"\n";
	}
}
//Matrix operations

vcc addMatrix(vcc A,vcc B){
	matrix_init p(A);
       
	for(int i=0;i<A.size();i++){
		for(int j=0;j<A[0].size();j++){
			p.setElement(i,j,A[i][j]+B[i][j]);
			
		}
		
	}
	return p.getMatrix();
}


vcc multiplyMatrix(vcc A,vcc B){
  vcc p(A.size(),vector<double>(B[0].size()));

 for(int i=0;i<A.size();i++){
	for(int j=0;j<B[0].size();j++){
	       double sum=0;
       		for(int k=0;k<A[0].size();k++){
	 sum=sum+A[i][k]*B[k][j];		
		}
	p[i][j]=sum;
	}
 }
return p;
}

//Convienice functions
void addVector(vector<double>& A,vector<double> B){
	if((A).size()!=B.size()){cout<<"Vector cannot be added \n";}
	else{for(int i=0;i<(A).size();i++){A[i]=(A[i]+B[i]);}}
}

void multVector(vector<double>& A,vector<double> B){
	if(A.size()!=B.size()){cout<<"Vectors cannot be multiplied";}
	else{for(int i=0;i<A.size();i++){A[i]=(A[i]*B[i]);}}

}
void multVector(vector<double>& A,double B){
	for(int i=0;i<A.size();i++){A[i]=(A[i]*B);}

}
vcc getInternal(vcc A,string flag){
vcc Acopy=A;
vcc L(A.size(),vector<double>(A.size()));
try{
	if(flag == "identity"){
		if(A.size()!=A[0].size()){cout<<"\n matrix is not square\n ";throw 345;}
		else{
			for(int i=0;i<A[0].size();i++){
				for(int j=0;j<A[0].size();j++){
				if(i==j){L[i][j]=1;}
		                else{L[i][j]=0;}
				}
			}
		}
	return L;
	}
	else{
		int l = A[0].size();
		L = getInternal(A , "identity");
		for(int i=0;i<A[0].size();i++){
			for(int k=0;k<l;k++){
				if(k==i){
					if(A[k][i]==0&&k==(l-1)){A=Acopy;throw 000; }      //if last diagonal elemnt is 0(others have been set 1)
					else if(A[k][i]==0){int p=0;while(A[p][i]==0&&p<l){p++;if(p==l){throw 002;}} addVector(A[k],A[p]);}//ifdiagonalelement is0
				}
 				else if(k>i){
					vector<double> p=A[i];
					double a=A[k][i]/A[i][i];
					multVector(p,-a);
					L[k][i]=a;
					addVector(A[k],p);
				}
			}
		}
	if(flag == "lower") return L;	
	if(flag == "upper") return A;
       	throw 404; 	
	}
}
catch(int myNum){
	if(myNum==345){cout<<"Error: "<<myNum;}cout<<" matrix is not square\n ";}
	else if(myNum==404){cout<<"Error: "<<myNum<<" invalid Flag\n";}
}

} // get internal end

							//Matrix inversion


void matrix_init::invert(){
//Identity Matrix
vcc arrcopy=arr;
vcc Iden = getInternal(arr ,"identity");
try{

//Row echelon form
    if(arr.size()!=arr[0].size()){arr=arrcopy;throw 345; }
	else{
	for(int i=0;i<arr.size();i++){ 
		for(int k=0;k<arr.size();k++){
			 if(k==i){
			if(arr[k][i]==0&&k==(arr.size()-1)){arr=arrcopy;throw 000; }      //if last diagonal elemnt is 0(others have been set 1)
			else if(arr[k][i]==0){int p=0;while(arr[p][i]==0){p++;} addVector(arr[k],arr[p]);}   //if diagonal element is zero
			else if(arr[k][i]!=1){double val=arr[k][i];multVector(arr[k],1/val);multVector(Iden[k],1/val);}
			}
			else if (k>i){
				if(arr[k][i]!=0){
				vector<double> p=arr[i];vector<double> s=Iden[i];
				multVector(p,arr[k][i]);multVector(s,arr[k][i]);
				multVector(p,-1);multVector(s,-1);
				addVector(arr[k],p);addVector(Iden[k],s);}
			}
/*	//Printing Between Changes              //Here
for(int i=0;i<arr.size();i++){
cout<<endl;
for(int j=0;j<arr.size();j++){cout<<arr[i][j]<<"\t";}
cout<<" | ";
for(int j=0;j<arr.size();j++){cout<<Iden[i][j]<<" ";}
}
//BaS IDHAR TAK                                //Here*/
		 }
	}
}

//Reduced Row echelon
for(int i=arr.size()-1;i>=0;i--){
	for(int k=0;k<arr.size();k++){
		if(k<i&&arr[k][i]!=0){
		vector<double> p=arr[i];vector<double> s=Iden[i];
		multVector(p,arr[k][i]);multVector(s,arr[k][i]);
		multVector(p,-1);multVector(s,-1);
		addVector(arr[k],p);addVector(Iden[k],s);
		 }	
	}
}
cout<<endl<<endl<<endl<<endl;
swap(arr,Iden);
}catch(int myNum){
	cout<<"Error : "<<myNum<<endl;
	if(myNum==345){cout<<"Matrix is not square, inverse does not existi\n";}
	else{cout<<"Matirx not invertible, determinant is zero\n";}
	}

}



                                                   //Linear Algebra

vector<double> getX(vcc A,vector<double> B){LRUCache temp(1);return  getX(A, B, temp);}
vector<double> getX(vcc A,vector<double> B,LRUCache& cache)
{
try{
    if(A.size()!=A[0].size()){throw 000;}
    if(A.size()!=B.size()){throw 001;}
int l=A.size();
vcc L( l,vector<double> (l) );vcc Acopy=A;vcc nullvct = {{0}};
if((cache.getL(A))!=nullvct){L = cache.getL(A) ; A = cache.getU(A) ;}
else{
//initalise L
for(int i=0;i<l;i++){
	for(int k=0;k<l;k++){
	if(k<i){L[k][i]=0;}
	else if(k==i){L[k][i]=1;}
	}
}



    for(int i=0;i<A[0].size();i++){
    	for(int k=0;k<l;k++){
		 if(k==i){
			if(A[k][i]==0&&k==(l-1)){A=Acopy;throw 000; }      //if last diagonal elemnt is 0(others have been set 1)
			else if(A[k][i]==0){int p=0;while(A[p][i]==0&&p<l){p++;if(p==l){throw 002;}} addVector(A[k],A[p]);}//ifdiagonalelement is0
			}
 		else if(k>i)
		{
		vector<double> p=A[i];
		double a=A[k][i]/A[i][i];
		multVector(p,-a);
		L[k][i]=a;
		addVector(A[k],p);
		}
	}
    }

>>>>>>> integrate2
for(int i=0;i<l;i++){
	for(int j=0;j<l;j++){cout<<L[i][j]<<"\t";}
	cout<<" | ";
	for(int j=0;j<l;j++){cout<<A[i][j]<<"\t";}
	cout<<endl;

   }
cache.put(Acopy , L , A);
}
//LU decomposition completed
//Solving 
vector<double> Z(l);

for(int n=0;n<l;n++){
	double postsum=0;
	for(int s=0;s<n;s++){postsum=postsum+L[n][s]*Z[s];}
	Z[n] = (B[n]-postsum)/L[n][n];
}
cout<<endl;
vector<double> X(l);

for(int n=l-1;n>=0;n--){
 	double presum=0;
	for(int s=l-1;s>n;s--){presum = presum + X[s]*A[n][s];}
	X[n]=(Z[n]-presum)/A[n][n];
}

A=Acopy;

return X;
//try end
}
catch(int myNum){
	if(myNum==000){cout<<"A is not square";}
	else if(myNum==001){cout<<"\n A and B dont have same rows\n";}	
            }
}






					//LRU cache


Node::Node(){next=nullptr;prev=nullptr;/*std::cout << "\033[38;5;208m" << "Node created" << "\033[0m\n";*/} //Node constructor

LRUCache::LRUCache(int capacity){			//Constructor
cout<<"\033[34m"<<"cache making\n";
	Head->prev = Tail; Tail->next = Head;
	{//temp scope
	Node* temp = Head;
	for(int i=1;i<=capacity;i++){
		Tail->next = new Node;
		Tail->next->prev=Tail;
		Tail->next->next=temp;
		temp->prev = Tail->next;
		temp = Tail-> next;
	}
	}//Killer
cout<<"\033[34m"<<"cache innitated\n\n"<<"\033[0m";
}


vcc LRUCache::getL(vcc key){				//GET L

	bool itin=0;		  			
	Node* curr = Tail;
	while (curr!=wat_lev){
		curr = curr->next;
		if((curr->val)==key){itin = 1;break;}
	}
					
	if(itin){					//getL condition
		put(key, curr->Lower, curr->Upper);
		return wat_lev->Lower;
	}
	else{
		cout<<"cache miss, key-val put. Key row1: ";
		for(int j=0;j< key.size();j++){cout<<key[0][j]<<" ";}
		cout<<endl;
		return {{0}};
       	}

}

vcc LRUCache::getU(vcc key){				//GET U
	
	bool itin = 0;	
	Node* curr =Tail;
	while (curr!=wat_lev){
		curr = curr->next;
		if(curr->val==key){itin = 1;break;}
	}
	if(itin){					//getL condition
		put(key , curr->Lower, curr->Upper);
		return wat_lev->Upper;
	}
	else{
		cout<<"cache miss, key-val put. Key row1: ";
		for(int j=0;j< key.size();j++){cout<<key[0][j]<<" ";}
		cout<<endl;
		return {{0}};

	}


}

void LRUCache::put(vcc key,vcc low,vcc up){		//PUT
	bool itin = 0;
	Node* curr = Tail;
	while(curr!=wat_lev){
		curr=curr->next;
		if(curr->val==key){itin = 1;break;}
	}
                if((!itin)&&(wat_lev!=Head->prev)) {
                        wat_lev=wat_lev->next;  
                        wat_lev->val=key;
                        wat_lev->Lower = low;
                        wat_lev->Upper = up;
                }
                else {
			{//temp scope
			Node* temp = wat_lev->next;
                        wat_lev->next = new Node;
                        wat_lev->next->prev = wat_lev;
                        wat_lev = wat_lev->next;
                        temp->prev = wat_lev;wat_lev->next = temp; 
	   		}//killer	
                        
                        wat_lev->val = key;
                        wat_lev->Lower = low;
                        wat_lev->Upper = up;

                        if(!itin){curr = Tail->next;}                                       //put condition
                        
			curr->prev->next = curr->next;
                        curr->next->prev = curr->prev;  
                        delete curr;
                        
                }
}


