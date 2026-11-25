#include <iostream>

struct Node{
	public:
	int data;
	Node* next;

Node(int d){
		data= d;
		next=nullptr;
	}
Node(int d,Node*& prev){
		prev->next=this;
		this->data=d;
		this->next=nullptr;
	}
};





struct LinkedList{
		public:
	 Node* head;
	LinkedList(int d){head = new Node(d);}
        void append(int d){
		Node* curr=head;
		while((curr->next)!=nullptr){
			curr=(curr->next);
		}
		(curr->next)=new Node(d);
	}
	int give(int k){
		Node* curr=head;
		for(int i=0;i<k&&((curr->next)!=nullptr);i++){
			curr=curr->next;
		}
		return curr->data;	
	}



	Node* iterxtor(){return head;}


};



int main(){
std::cout<<"int main has started"<<std::endl;

LinkedList humrolist(10);
humrolist.append(5);
humrolist.append(7);
std::cout<<humrolist.give(3);

return 0;
}
