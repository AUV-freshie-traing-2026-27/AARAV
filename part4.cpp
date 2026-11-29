# include <iostream>
# include "MatrixLib.hpp"


int main(){

LRUCache cache(3);

Node* temp = cache.Tail->next;
while(temp!=cache.Head){
	if(temp==nullptr){break;}
	cout<< temp->Lower[0][0] <<" "<< temp->Upper[0][0]<<endl;
	temp = temp-> next;
}


return 0;
}
