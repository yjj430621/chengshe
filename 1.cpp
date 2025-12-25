//任务描述
//请你设计C / C++程序进行集合计算。要求先用链表存储两个正整数集合A和B（从键盘输入集合的元素，以 - 1结束输入），
//然后计算A和B的交集、并集与差集A - B，再输出计算结果，结果集合中的元素按升序排序，最后删除所有动态变量。
//
//输入格式
//两行
//第一行：若干个正整数（代表集合A，最后输入一个 - 1）
//第二行：若干个正整数（代表集合B，最后输入一个 - 1）
//
//输出格式
//三行
//第一行：若干个正整数（代表交集A∩B，正整数之间用空格分隔，若集合非空，结尾同样输出空格）
//第二行：若干个正整数（代表并集A∪B，正整数之间用空格分隔，若集合非空，结尾同样输出空格）
//第三行：若干个正整数（代表差集A - B，正整数之间用空格分隔，若集合非空，结尾同样输出空格）
//
//样例
//输入：
//1 2 3 5 7 - 1
//1 2 3 4 5 6 - 1
//预期输出：
//1 2 3 5
//1 2 3 4 5 6 7
//7

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct Node {
	int data;
	Node* next;
}Node;

Node* create();
Node* sort(Node* head);
Node* insert(Node* head, Node* pre);
void Delete(Node** head);
Node* bingji(Node* headA, Node* headB);
Node* jiaoji(Node* headA, Node* headB);
Node* chaji(Node* headA, Node* headB);
Node* deep_copy(Node* head);
void print(Node* head);
bool is_duplicate(Node* head, int data) {
	Node* cur = head;
	while (cur) {
		if (cur->data == data) {
			return true;
		}
		cur = cur->next;
	}
	return false;
}

int main() {
	Node* headA = create();
	Node* headB = create();
	headA = sort(headA);
	headB = sort(headB);
	Node* Jiaoji = jiaoji(headA, headB);
	Node* Bingji = bingji(headA, headB);
	Node* Chaji = chaji(headA, headB);
	print(Jiaoji);
	printf("\n");
	print(Bingji);
	printf("\n");
	print(Chaji);
	Delete(&headA);
	Delete(&headB);
	Delete(&Jiaoji);
	Delete(&Bingji);
	Delete(&Chaji);
	return 0;
}

Node* create() {
	int temp;
	Node* head = NULL;
	Node* current = NULL;
	scanf_s("%d", &temp);
	while (temp != -1) {
		Node* p = (Node*)malloc(sizeof(Node));
		p->data = temp;
		p->next = NULL;
		if (!head) {
			head = p;
			current = p;
		}
		else {
			current->next = p;
			current = current->next;
		}
		scanf_s("%d", &temp);
	}
	return head;
}

//Node* create() {
//	Node* head = NULL;
//	int temp;
//	Node* current = head;
//	while (scanf_s("%d", &temp) && temp != -1) {
//		Node* p = (Node*)malloc(sizeof(Node));
//		p->data = temp;
//		p->next = NULL;
//
//		if (head == NULL) {
//			head = p;
//			current = p;
//		}
//		else {
//			current->next = p;
//			current = p;
//		}
//	}
//
//	return head;
//}

void print(Node* head) {
	if (!head) {
		return;
	}
	Node* current = head;
	while (current) {
		printf("%d ", current->data);
		current = current->next;
	}
}

void Delete(Node** head) {
	Node* current;
	while (*head) {
		current = *head;
		*head = (*head)->next;
		current->next = NULL;
		free(current);
	}
}

Node* deep_copy(Node* head) {
	Node* new_head = NULL;
	Node* current = head;
	Node* cur = new_head;
	while (current) {
		Node* p = (Node*)malloc(sizeof(Node));
		p->data = current->data;
		p->next = NULL;
		if (!new_head) {
			new_head = p;
			cur = p;
		}
		else {
			cur->next = p;
			cur = cur->next;
		}
		current = current->next;
	}
	return new_head;
}

Node* jiaoji(Node* headA, Node* headB) {
	Node* new_headA = deep_copy(headA);
	Node* new_headB = deep_copy(headB);
	Node* head = NULL;
	Node* temp = head;
	Node* current = new_headA;
	while (current) {
		Node* cur = new_headB;
		while (cur) {
			if (current->data == cur->data && !is_duplicate(head, current->data)) {
				Node* p = (Node*)malloc(sizeof(Node));
				p->data = current->data;
				p->next = NULL;
				if (!head) {
					head = p;
					temp = p;
				}
				else {
					temp->next = p;
					temp = temp->next;
				}
				break;
			}
			cur = cur->next;
		}
		current = current->next;
	}
	Delete(&new_headA);
	Delete(&new_headB);
	return head;
}

Node* bingji(Node* headA, Node* headB) {
	Node* new_headA = deep_copy(headA);
	Node* current = headB;
	while (current) {
		Node* p = (Node*)malloc(sizeof(Node));
		p->data = current->data;
		p->next = NULL;
		if (!is_duplicate(new_headA, p->data)) {
			new_headA = insert(new_headA, p);
		}
		current = current->next;
	}
	return new_headA;
}

Node* chaji(Node* headA, Node* headB) {
	Node* head = NULL;
	Node* curr = head;
	Node* currA = headA;
	while (currA) {
		if (!is_duplicate(headB, currA->data)) {
			Node* p = (Node*)malloc(sizeof(Node));
			p->data = currA->data;
			p->next = NULL;
			head = insert(head, p);
		}
		currA = currA->next;
	}
	return head;
}

Node* sort(Node* head) {
	if (!head)return head;
	if (!head->next)return head;
	Node* current = head->next;
	head->next = NULL;
	while (current){
		Node* pre = current;
		current = current->next;
		head = insert(head, pre);
	}
	return head;
}

Node* insert(Node* head, Node* pre) {
	if (!head) {
		head = pre;
		pre->next = NULL;
		return head;
	}
	if (pre->data < head->data) {
		pre->next = head;
		head = pre;
		return head;
	}
	Node* p = head;
	Node* q = head;
	while (q) {
		if (q->data > pre->data) {
			break;
		}
		p = q;
		q = q->next;
	}
	p->next = pre;
	pre->next = q;
	return head;
}