#include <iostream>

struct Node{
		private:
	int data;
	Node* next;
		public:	
Node(int d){
		data= d;
		next=nullptr;
	}
Node(int d,Node* prev){
		prev->next=this
		this->data=d;
		this->next=nullptr
	}
};


struct LinkedList{
		public:
	const Node* head;
LinkeList(int d){ head = new Node(d);}
Node* iterxter=head;






};



int main(){
	
}
