# include <iostream>
# include "MatrixLib.hpp"

int main(){

LRUCache cache(3);
cache.put( {{10}} , {{1}} , {{-1}} );
cache.put( {{20}} , {{2}} , {{-2}} );
cache.put( {{30}} , {{3}} , {{-3}} );
cache.put( {{40}} , {{4}} , {{-4}} );

Node* tump = cache.Tail->next;
while(tump!=cache.Head){
	cout<<tump->val[0][0]<<" /_0-0_/ "<< tump->Lower[0][0] <<" "<< tump->Upper[0][0]<<endl;
	tump = tump-> next;
}
cache.put( {{10}} , {{1}} , {{-1}} );

 tump = cache.Tail->next;
while(tump!=cache.Head){
	cout<<tump->val[0][0]<<" /_0-0_/ "<< tump->Lower[0][0] <<" "<< tump->Upper[0][0]<<endl;
	tump = tump-> next;
}


return 0;
}
