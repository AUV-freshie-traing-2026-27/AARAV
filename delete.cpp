#include <iostream>
#include "MatrixLib.hpp"


int main(){
vcc yeh = {{2,2,4},{3,7,6},{1,2,3}};
vector<double> dal={1,2,3};
matrix_init A(yeh);
A.invert();
vcc voh = getInternal(yeh,"lower");
vcc yesabh = getInternal(yeh,"upper");
for(int i=0;i<voh.size();i++){
	for(int j=0;j<voh[0].size();j++){
		cout<<voh[i][j]<<" ";
	}
	cout<<" | ";	
	for(int j=0;j<yesabh[0].size();j++){
		cout<<yesabh[i][j]<<" ";
	}
	cout<<endl;
}
vector<double> roti = getX(yeh,dal);
for(int i=0;i<3;i++){cout<<roti[i]<<" ";}
return 0;
}
