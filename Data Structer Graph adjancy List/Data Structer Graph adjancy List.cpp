#include <iostream>
#include <vector>
using namespace std;
struct Node {
	int data;
	Node* next;
};
class Queue {
private:
	Node* front;
	Node* rear;
public:
	Queue() {
		front = nullptr;
		rear = nullptr;
	}
	bool IsEmpty() {
		return front == nullptr;
	}
	void enqueue(int value) {
		Node* newNode = new Node;
		newNode->data = value;
		newNode->next = nullptr;
		if (front == nullptr) {
			front = newNode;
			rear = newNode;
			return;
		}
		rear->next = newNode;
		rear = newNode;
	}
	void dequeue() {
		if (front == nullptr)return;
		Node* temp = front;
		front = front->next;
		delete temp;
		if (front == nullptr)
			rear = nullptr;
	}
	int peek() {
		if (front == nullptr)return -1;
		return front->data;
	}
	void Print() {
		Node* current = front;
		while (current != nullptr) {
			cout << current->data << " ";
			current = current->next;
		}
		cout << endl;
	}
};
class stack {
private:
	Node* top;
public:
	stack() {
		top = nullptr;
	}
	void pop() {
		if (IsEmpty())
			return;
		Node* temp = top->next;
		delete top;
		top = temp;
	}
	void push(int value) {
		Node* temp = new Node;
		temp->data = value;
		temp->next = top;
		top = temp;
	}
	bool IsEmpty() {
		return top == nullptr;
	}
	int peek() {
		if (IsEmpty())
			return -1;
		return top->data;
	}
	~stack() {
		while (!IsEmpty()) {
			pop();
		}
	}
};


class Graph {
private:
	vector<int> adj[100];
	int vertices;
	void DFS(int current, bool visited[]) {
		visited[current] = true;
		cout << current << " ";
		for (int x : adj[current]) {
			if (visited[x] == false) {
				DFS(x, visited);
			}
		}
	}
	bool DFS_Cycle(int current, bool visited[], int parent) {
		visited[current] = true;
		for (int x : adj[current]) {
			if (visited[x] == false) {
				if (DFS_Cycle(x, visited, current)) {
					return true;
					
				}
			}
			else if (x != parent)return true;
		}
		return false;
	}
	bool DFS_Cycle_Directed(int current, bool InStack[], bool visited[]) {		
		visited[current] = true;
		InStack[current] = true;
		for (int x : adj[current]) {
			if (visited[x] == false) {
				if (DFS_Cycle_Directed(x, InStack, visited))return true;
			}
			else if (InStack[x] == true)return true;

		}
		InStack[current] = false;
		return false;

	}
	bool DFS_Topological(int current, bool visited[],bool InStack[], stack& s) {
		visited[current] = true;
		InStack[current] = true;
		for (int x : adj[current]) {
			if (visited[x] == false) {
				if (DFS_Topological(x, visited, InStack, s))
				{
					return true;
				}
			;
			}
			else if (InStack[x] == true) {
				return true;
			}
		}
		s.push(current);
		InStack[current] = false;
		return false;
	}
public:
	Graph(int v) {
		vertices = v;
	}
	void AddEdge(int source, int destination) {
		if (source < 0 || source >= vertices ||
			destination < 0 || destination >= vertices ||
			source == destination)
			return;
		adj[source].push_back(destination);
		
	}
	int OutDegree(int vertex) {
		if (vertex < 0 || vertex >= vertices)return -1;
		return adj[vertex].size();
	}
	int InDegree(int vertex) {
		if (vertex < 0 || vertex >= vertices)return -1;
		int count = 0;
		for (int i = 0;i < vertices;i++) {
			for (int x : adj[i]) {
				if (vertex == x) {
					count++;
				}
			}
		}
		return count;
	}
	void Print() {
		for (int i = 0;i < vertices;i++) {
			cout << i << " : ";
			for (int j : adj[i]) {
				cout << j << " ";
			}
			cout << endl;
		}
	}
	void PrintNeighbors(int vertex) {
		if (vertex < 0 || vertex >= vertices)return;
		for (int x : adj[vertex]) {
			cout << x << " ";
		}
	}
	void BFS(int start) {
		Queue q;
		bool visited[100];
		for (int i = 0;i < vertices;i++) {
			visited[i] = false;
		}
		visited[start] = true;
		q.enqueue(start);
		while (!(q.IsEmpty())) {
			int current = q.peek();
			q.dequeue();
			cout << current << " ";
			for (int neighbor:adj[current]) {
				if (visited[neighbor] == false) {
					visited[neighbor] = true;
					q.enqueue(neighbor);
				}
			}
		}
	}
	void DFS(int start) {
		bool visited[100];
		for (int i = 0;i < vertices;i++) {
			visited[i] = false;
		}
		DFS(start, visited);
	}
	int CountConnectedComponents() {
		int count = 0;
		bool visited[100];
		for (int i = 0;i < vertices;i++) {
			visited[i] = false;
		}
		for (int i = 0;i < vertices;i++) {

			if (visited[i] == false) {
				DFS(i, visited);
				count++;
			}

		}
		return count;
	}
	int ShortestPath(int start, int destination) {
		if (start >= vertices || destination >= vertices || start < 0 || destination < 0)return -1;
		bool visited[100];
		int distance[100];
		int parent[100];
		for (int i = 0;i < vertices;i++) {
			visited[i] = false;
			distance[i] = -1;
			parent[i] = -1;
		}
		Queue q;
		visited[start] = true;
		distance[start] = 0;
		q.enqueue(start);
		while (!(q.IsEmpty())) {
			int current = q.peek();
			q.dequeue();
			for (int x : adj[current]) {
				if (visited[x] == false) {
					visited[x] = true;
					q.enqueue(x);
					distance[x] = distance[current] + 1;
					parent[x] = current;
				}
			}

		}
		if (distance[destination] == -1) {
			return -1;
		}
		int path[100];
		int pathSize = 0;

		int current = destination;
		while (current != -1) {
			path[pathSize] = current;
			pathSize++;
			current = parent[current];
		}// ممكن كنا قادرين نديرو في بلاصة array path نعوضوها ب stack path
		for (int i = pathSize - 1;i >=0;i--) {
			cout << path[i] << " ";
		}
		cout << endl;
		return distance[destination];
	}
	
	bool HasCycle() {
		bool visited[100];
		for (int i = 0;i < vertices;i++) {
			visited[i] = false;
		}
		for (int i = 0;i < vertices;i++) {
			if (visited[i] == false) {
				if (DFS_Cycle(i, visited, -1))return true;
			}
		}
		return false;
	}
	bool HasCycleDirected() {
		
		bool visited[100];
		bool InStack[100];
		for (int i = 0;i < vertices;i++) {
			visited[i] = false;
			InStack[i] = false;
		}
		for (int i = 0;i < vertices;i++) {
			if (visited[i] == false) {
				if (DFS_Cycle_Directed(i, InStack, visited)) {
					return true;
				}

			}
		}
		return false;
	}
	void TopologicalSort() {
		int indegree[100];		
		for (int i = 0;i < 100;i++) {
			indegree[i] = 0;
		}
		for (int i = 0;i < vertices;i++) {
			for (int x : adj[i]) {
				
					indegree[x]++;
				
			}
		}
		Queue q;
		for (int i = 0;i < vertices;i++) {
			if (indegree[i] == 0) {
				q.enqueue(i);
			}
		}
		int count = 0;
		while (!(q.IsEmpty())) {
			int current = q.peek();
			q.dequeue();
			cout << current << " ";
			count++;
			for (int x:adj[current]) {
				indegree[x]--;
				if (indegree[x] == 0) {
					q.enqueue(x);
				}
			}
		}
		if (count != vertices) {
			cout << endl << "Cycle exists" << endl;
			return;
		}
	}
	void Topologicalsort() {
		int Indegree[100];
		for (int i = 0;i < vertices;i++) {
			Indegree[i] = 0;
		}
		for (int i = 0;i < vertices;i++) {
			for (int x : adj[i]) {
				Indegree[x]++;
			}
		}
		Queue q;
		for (int i = 0;i < vertices;i++) {
			if (Indegree[i] == 0) {
				q.enqueue(i);
			}
		}
		while (!(q.IsEmpty())) {
			int current = q.peek();
			q.dequeue();
			cout << current << " ";
			for (int x : adj[current]) {
				Indegree[x]--;
				if (Indegree[x] == 0) {
					q.enqueue(x);
				}
			}
		}
	}
	void TopologicalOrder() {
		stack s;
		bool InStack[100];
		bool visited[100];
		for (int i = 0;i < vertices;i++) {
			visited[i] = false;
			InStack[i] = false;
		}
		for (int i = 0;i < vertices;i++) {
			if (visited[i] == false) {
				if (DFS_Topological(i, visited, InStack, s)) {
					cout << "Cycle detected.";
					return;
				};
			}
		}
		for (int i = 0;i < vertices;i++) {
			cout << s.peek() << " ";
			s.pop();
		}
	}
	bool IsDAG() {
		bool InStack[100];
		bool visited[100];
		stack s;
		for (int i = 0;i < vertices;i++) {
			InStack[i] = false;
			visited[i] = false;
		}
		for (int i = 0;i < vertices;i++) {

			if (visited[i] == false) {
				if (DFS_Topological(i, visited, InStack, s)) {
					return false;
				}
			}
		}
		return true;
	}
};
int main() {
	Graph S(6);
	S.AddEdge(0, 2);
	S.AddEdge(1, 2);
	S.AddEdge(1, 3);
	S.AddEdge(2, 4);
	S.AddEdge(3, 4);
	S.AddEdge(4, 5);
	S.AddEdge(5, 2);
	S.TopologicalOrder();
}