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


//#include<stdio.h>
//#include<stdlib.h>
//
//typedef struct Node {
//	int data;
//	Node* next;
//}Node;
//
//Node* create();
//void Delete(Node* head);
//Node* sort(Node* head);
//Node* jiaoji(Node* headA, Node* headB);
//Node* bingji(Node* headA, Node* headB);
//Node* chaji(Node* headA, Node* headB);
//Node* insert(Node* head, Node* pre);
//void Print(Node* head);
//Node* deep_copy(Node* head);
//
//int man() {
//	Node* headA = create();
//	Node* headB = create();
//	headA = sort(headA);
//	headB = sort(headB);
//	Node* Jiaoji = jiaoji(headA, headB);
//	Node* Bingji = bingji(headA, headB);
//	Node* Chaji = chaji(headA, headB);
//	Print(Jiaoji);
//	printf("\n");
//	Print(Bingji);
//	printf("\n");
//	Print(Chaji);
//	Delete(Jiaoji);
//	Delete(Bingji);
//	Delete(Chaji);
//	Delete(headA);
//	Delete(headB);
//	return 0;
//}
//
//void Delete(Node* head) {
//	while (head) {
//		Node* current = head;
//		head = head->next;
//		current->next = NULL;
//		free(current);
//	}
//	free(head);
//}
//
//void Print(Node* head) {
//	if (head == NULL) {
//		return;
//	}
//	Node* current = head;
//	while (current->next) {
//		printf("%d ", current->data);
//		current = current->next;
//	}
//	printf("%d", current->data);
//}
//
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
//
//Node* sort(Node* head) {
//	if (!head)return head;
//	if (!head->next)return head;
//	Node* current = head->next;
//	head->next = NULL;
//	while (current) {
//		Node* pre = current;
//		current = current->next;
//		head = insert(head, pre);
//	}
//	return head;
//}
//
//Node* insert(Node* head, Node* pre) {
//	if (pre->data < head->data) {
//		pre->next = head;
//		head = pre;
//		return head;
//	}
//	if (pre->data == head->data) {
//		return head;
//	}
//	Node* current = head;
//	Node* temp = current;
//	while (current) {
//		if (current->data == pre->data)return head;
//		if (current->data > pre->data) {
//			break;
//		}
//		temp = current;
//		current = current->next;
//	}
//	temp->next = pre;
//	pre->next = current;
//	return head;
//}
//
//Node* jiaoji(Node* headA, Node* headB) {
//	Node* head = NULL;
//	Node* tail = NULL;
//	Node* currA = headA;
//	Node* currB = headB;
//
//	while (currA != NULL && currB != NULL) {
//		if (currA->data == currB->data) {
//			// 插入交集节点（去重）
//			Node* p = (Node*)malloc(sizeof(Node));
//			if (p == NULL) {
//				perror("malloc failed");
//				exit(1);
//			}
//			p->data = currA->data;
//			p->next = NULL;
//
//			if (head == NULL) {
//				head = p;
//				tail = p;
//			}
//			else {
//				// 去重（避免重复添加相同元素）
//				if (tail->data != p->data) {
//					tail->next = p;
//					tail = p;
//				}
//				else {
//					free(p);
//				}
//			}
//			currA = currA->next;
//			currB = currB->next;
//		}
//		else if (currA->data < currB->data) {
//			currA = currA->next;
//		}
//		else {
//			currB = currB->next;
//		}
//	}
//	return head;
//}
//
//Node* bingji(Node* headA, Node* headB) {
//	Node* head = deep_copy(headA);
//	Node* currB = headB;
//
//	while (currB != NULL) {
//		Node* p = (Node*)malloc(sizeof(Node));
//		if (p == NULL) {
//			perror("malloc failed");
//			exit(1);
//		}
//		p->data = currB->data;
//		p->next = NULL;
//
//		head = insert(head, p);
//		currB = currB->next;
//	}
//	return head;
//}
//
//Node* deep_copy(Node* head) {
//	if (head == NULL) return NULL;
//
//	Node* new_head = NULL;
//	Node* new_tail = NULL;
//	Node* curr = head;
//
//	while (curr != NULL) {
//		Node* p = (Node*)malloc(sizeof(Node));
//		if (p == NULL) {
//			perror("malloc failed");
//			exit(1);
//		}
//		p->data = curr->data;
//		p->next = NULL;
//
//		if (new_head == NULL) {
//			new_head = p;
//			new_tail = p;
//		}
//		else {
//			new_tail->next = p;
//			new_tail = p;
//		}
//		curr = curr->next;
//	}
//	return new_head;
//}
//
//Node* chaji(Node* headA, Node* headB) {
//	Node* head = NULL;
//	Node* tail = NULL;
//	Node* currA = headA;
//	Node* currB = headB;
//
//	while (currA != NULL) {
//		int is_match = 0;
//		while (currB != NULL && currB->data <= currA->data) {
//			if (currB->data == currA->data) {
//				is_match = 1;
//				break;
//			}
//			currB = currB->next;
//		}
//		if (!is_match) {
//			Node* p = (Node*)malloc(sizeof(Node));
//			if (p == NULL) {
//				perror("malloc failed");
//				exit(1);
//			}
//			p->data = currA->data;
//			p->next = NULL;
//
//			if (head == NULL) {
//				head = p;
//				tail = p;
//			}
//			else {
//				// 去重
//				if (tail->data != p->data) {
//					tail->next = p;
//					tail = p;
//				}
//				else {
//					free(p);
//				}
//			}
//		}
//		currA = currA->next;
//	}
//	return head;
//}

