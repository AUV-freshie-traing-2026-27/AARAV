# include <iostream>
# include "MatrixLib.hpp"

int main(){

LRUCache cache(3);
cache.put( {{10}} , {{1}} , {{-1}} );
cache.put( {{20}} , {{2}} , {{-2}} );
cache.put( {{30}} , {{3}} , {{-3}} );

vcc uskalow;vcc uskaup;
uskalow = cache.getL({{20}});
uskaup = cache.getU({{20}});

cout<<endl<<uskalow[0][0]<<uskaup[0][0]<<endl;
Node* tump = cache.Tail->next;
while(tump!=cache.Head){
	cout<<tump->val[0][0]<<" /_0-0_/ "<< tump->Lower[0][0] <<" "<< tump->Upper[0][0]<<endl;
	tump = tump-> next;
}

cache.put( {{40}} , {{4}} , {{-4}} );

tump = cache.Tail->next;
while(tump!=cache.Head){
	cout<<tump->val[0][0]<<" /_0-0_/ "<< tump->Lower[0][0] <<" "<< tump->Upper[0][0]<<endl;
	tump = tump-> next;
}
uskalow = cache.getL({{10}});
uskaup = cache.getU({{10}});
uskalow = cache.getL({{30}});
uskaup = cache.getU({{30}});

cout<<endl<<uskalow[0][0]<<uskaup[0][0]<<endl;

tump = cache.Tail->next;
while(tump!=cache.Head){
	cout<<tump->val[0][0]<<" /_0-0_/ "<< tump->Lower[0][0] <<" "<< tump->Upper[0][0]<<endl;
	tump = tump-> next;
}

return 0;
}
