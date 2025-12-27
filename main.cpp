#include <bits/stdc++.h>
using namespace std;

const int MAXKEYS {20};

struct  node
{
   int key{-1};
   void* child {nullptr}; // point to the Nodes having Keys [key, nxt->key)
   node* nxt {nullptr};
   node(int pKey, void* childPtr, bool chk = true);

   node() = default;
};

struct  Node
{
   static inline int cntr = 0;
   int currenNoOfKeys {0};
   int id;
   node* head {nullptr};
   bool isRoot {0};
   bool isLeaf {0};
   Node* parentNode {nullptr};
   node* linking_node {nullptr};
   Node() : head{new node{}}, id{++cntr}{};
   ~Node(){
      delete head;
   }
};

node :: node(int pKey, void* childPtr, bool chk) : key{pKey}, child{childPtr}
{
   if(chk)((Node*)child)->linking_node = this;
}

struct Record{
   int pKey{-1};
   string name {};
};

class BPTREE {
   public:

   Node* root {nullptr};

   BPTREE(){
      root = new Node{};
      root->isRoot = true;
      root->isLeaf = true;
   }

   void Insert(int pKey, Record* recPtr){
      Node* currBTreeNode = root;

      while (true)
      {
         node* curr = currBTreeNode->head;
         while (curr->nxt and curr->nxt->key <= pKey)
         {
            curr = curr->nxt;
         }
         
         if(currBTreeNode->isLeaf){
            insertInLeaf(pKey, recPtr, curr, currBTreeNode);
            break;
         }
         else{
            currBTreeNode = (Node*)curr->child;
         }
      }
   }

   void insertInLeaf(int pKey, Record* recPtr, node* curr, Node* currBTreeNode){
      node* currNext = curr->nxt;
      node* newLeaf_node = new node{pKey, recPtr, 0};
      newLeaf_node->nxt = currNext;
      curr->nxt = newLeaf_node; 
      if(currBTreeNode->currenNoOfKeys == MAXKEYS){
         node* mid = midNode(currBTreeNode->head);
         Node* newBTreeNode = new Node{};
         newBTreeNode->head->nxt = mid->nxt;
         currBTreeNode->currenNoOfKeys = (MAXKEYS + 2) / 2 ;
         newBTreeNode->currenNoOfKeys = (MAXKEYS + 1) / 2;
         newBTreeNode->isLeaf = 1;
         

         if(currBTreeNode->parentNode == nullptr){
            currBTreeNode->parentNode = new Node{};
            currBTreeNode->parentNode->head->child = currBTreeNode;
            currBTreeNode->linking_node = currBTreeNode->parentNode->head;

            Node* parentNode = insertIntermediate(mid->nxt->key, currBTreeNode->parentNode, newBTreeNode);
            root = parentNode;
            parentNode->isRoot = 1;
            currBTreeNode->isRoot = 0;
            updateParent(parentNode); 
            updateParent(currBTreeNode->parentNode); 
         }
         else{
            Node* parentNode = insertIntermediate(mid->nxt->key, currBTreeNode->parentNode, newBTreeNode);
            updateParent(parentNode); 
            updateParent(currBTreeNode->parentNode); 

         }
         mid->nxt = nullptr;

      }  
      else{
         ++(currBTreeNode->currenNoOfKeys);
      }
   }

   Node* insertIntermediate(int pKey, Node* currBTreeNode, Node* childBTreeNode){
      node* curr = currBTreeNode->head;
      while (curr->nxt and curr->nxt->key <= pKey)
      {
         curr = curr->nxt;
      }
      node* newNode = new node{pKey, childBTreeNode};
      newNode->nxt = curr->nxt;
      curr->nxt = newNode;

      if(currBTreeNode->currenNoOfKeys == MAXKEYS){
         node* midPrev = midNodePrev(currBTreeNode->head);
         node* mid = midPrev->nxt;
         midPrev->nxt = nullptr;

         Node* newBTreeNode = new Node{};
         newBTreeNode->head->nxt = mid->nxt;
         newBTreeNode->head->child = mid->child;
         newBTreeNode->head->nxt = mid->nxt;
         currBTreeNode->currenNoOfKeys = MAXKEYS / 2;
         newBTreeNode->currenNoOfKeys = (MAXKEYS + 1) / 2;

         if(currBTreeNode->parentNode == nullptr){
            currBTreeNode->parentNode = new Node{};
            currBTreeNode->parentNode->head->child = currBTreeNode;
            currBTreeNode->linking_node = currBTreeNode->parentNode->head;

            Node* parentNode = insertIntermediate(mid->key, currBTreeNode->parentNode, newBTreeNode);
            root = parentNode;
            currBTreeNode->isRoot = 0;
            root->isRoot = 1;
            updateParent(parentNode); 
            updateParent(currBTreeNode->parentNode); 

         }
         else{
            Node* parentNode = insertIntermediate(mid->key, currBTreeNode->parentNode, newBTreeNode);
            updateParent(parentNode);
            updateParent(currBTreeNode->parentNode); 

         }

         delete mid;
         return newBTreeNode;
      }  
      else{
         ++(currBTreeNode->currenNoOfKeys);
         childBTreeNode->parentNode = currBTreeNode;
         updateParent(currBTreeNode);
         return currBTreeNode;
      }
      
   }

   void updateParent(Node* parentNode){
      node* curr = parentNode->head;
      while (curr)
      {
         ((Node*)curr->child)->parentNode = parentNode;
         ((Node*)curr->child)->linking_node = curr;
         curr = curr->nxt;
      }  
   }

   node* midNode(node* curr){
      node* mid = curr;
      node* fast = curr;
      while (fast and fast->nxt)
      {
         fast = fast->nxt->nxt;
         mid = mid->nxt;
      }
      return mid;
   }

   node* midNodePrev(node* curr){
      node* mid = curr; 
      node* fast = curr;
      node* prev = nullptr;
      while (fast and fast->nxt)
      {
         fast = fast->nxt->nxt;
         prev = mid;
         mid = mid->nxt;
      }
      return prev;
   }

   void deleteKey(int pKey){
      Node* currBTreeNode = root;
      
      while (true)
      {
         node* curr = currBTreeNode->head;
         node* prev = nullptr;
         while (curr->nxt and curr->nxt->key <= pKey)
         {
            prev = curr;
            curr = curr->nxt;
         }
         if(currBTreeNode->isLeaf){
            deleteInLeaf(pKey, prev, currBTreeNode);
            return;
         }
         else{
            currBTreeNode = (Node*)curr->child;
         }
      }
         
   }

   void deleteInLeaf(int pKey, node* prevDelete, Node* currBTreeNode){

      node* toDelete = prevDelete->nxt;
      node* nextDelete = toDelete->nxt;
      prevDelete->nxt = nextDelete;

      delete (Record*)toDelete->child;
      delete toDelete;
      
      --(currBTreeNode->currenNoOfKeys);
      if(currBTreeNode->isRoot or (currBTreeNode->currenNoOfKeys >= (MAXKEYS+1)/2)) return;

      node* parentLinking_node = currBTreeNode->linking_node;
      node* left_to_parentLinking_node = getLeft(currBTreeNode->parentNode, parentLinking_node);
      node* right_to_parentLinking_node = parentLinking_node->nxt;
      
      Node* leftNode = left_to_parentLinking_node ? (Node*)(left_to_parentLinking_node->child) : nullptr;
      Node* rightNode = right_to_parentLinking_node ? (Node*)(right_to_parentLinking_node->child) : nullptr;

      // cerr << "debugging deleteInLeaf.....\n";
      // cerr << "deleting pKey " << pKey << '\n';

      if(leftNode and (leftNode->currenNoOfKeys  > (MAXKEYS + 1)/2)){
         leftReDestribute(leftNode, currBTreeNode);
      }
      else if(rightNode and (rightNode->currenNoOfKeys > (MAXKEYS + 1)/2)){
         rightReDestribute(rightNode, currBTreeNode);
      }
      else if(leftNode){
         Merge(leftNode, currBTreeNode);
      }
      else{
         Merge(currBTreeNode, rightNode);
      }
  
   }

   void leftReDestribute(Node* leftNode, Node* currNode){

      node* node_to_shift = end_node_of_Node(leftNode);
      node* new_left_end_node = getLeft(leftNode, node_to_shift);
      new_left_end_node->nxt = nullptr;

      node_to_shift->nxt = currNode->head->nxt;
      currNode->head->nxt = node_to_shift;
      currNode->linking_node->key = currNode->head->nxt->key;

      ++(currNode->currenNoOfKeys);
      --(leftNode->currenNoOfKeys);
   }

   void rightReDestribute(Node* rightNode, Node* currNode){
      node* node_to_shift = rightNode->head->nxt;
      rightNode->head->nxt = node_to_shift->nxt;
      node_to_shift->nxt = nullptr;

      node* curr_Node_end_node = end_node_of_Node(currNode);
      curr_Node_end_node->nxt = node_to_shift;
      rightNode->linking_node->key = rightNode->head->nxt->key;
    
      ++(currNode->currenNoOfKeys);
      --(rightNode->currenNoOfKeys);    
   }

   void Merge(Node* leftNode, Node* currNode){
      // cerr << "Debug----Merge----\n";
      // printNode(leftNode);
      // printNode(currNode);
      // printNode(currNode->parentNode);
      
      node* curr_linking_node = currNode->linking_node;
      node* left_linking_node = leftNode->linking_node;
      node* left_end_node = end_node_of_Node(leftNode);
      left_end_node->nxt = currNode->head->nxt;
      left_linking_node->nxt = curr_linking_node->nxt;
      delete curr_linking_node;
      
      
      --(currNode->parentNode->currenNoOfKeys);
      leftNode->currenNoOfKeys += currNode->currenNoOfKeys;

      if(currNode->parentNode->isRoot and (currNode->parentNode->currenNoOfKeys == 0)){
         cerr << currNode->parentNode->currenNoOfKeys << '\n';
         leftNode->isRoot = 1;
         leftNode->parentNode = nullptr;
         leftNode->linking_node = nullptr;
         root = leftNode;
         delete currNode;
         return;
      }
      delete currNode;
      balanceIntermediateNode(leftNode->parentNode);
   }

   

   void balanceIntermediateNode(Node* currBTreeNode){
      // cerr << "Debugging balanceIntermediateNode\n";
      // printNode(currBTreeNode);
      if(currBTreeNode->currenNoOfKeys >= (MAXKEYS/2) or currBTreeNode->isRoot) return;
      
      node* parentLinking_node = currBTreeNode->linking_node;
      node* left_to_parentLinking_node = getLeft(currBTreeNode->parentNode, parentLinking_node);
      node* right_to_parentLinking_node = parentLinking_node->nxt;
      
      Node* leftNode = left_to_parentLinking_node ? (Node*)(left_to_parentLinking_node->child) : nullptr;
      Node* rightNode = right_to_parentLinking_node ? (Node*)(right_to_parentLinking_node->child) : nullptr;

      if(leftNode and (leftNode->currenNoOfKeys ) > (MAXKEYS / 2)){
         leftReDestributeAtIntermediate(leftNode, currBTreeNode);
      }
      else if(rightNode and (rightNode->currenNoOfKeys) > (MAXKEYS / 2)){
         rightReDestributeAtIntermediate(rightNode, currBTreeNode);
      }
      else if(leftNode){
         MergeIntermediate(leftNode, currBTreeNode);
      }
      else{
         MergeIntermediate(currBTreeNode, rightNode);
      }

   }

   void MergeIntermediate(Node* leftNode, Node* currNode){
      node* curr_linking_node = currNode->linking_node;
      node* left_linking_node = leftNode->linking_node;
      node* left_end_node = end_node_of_Node(leftNode);

      left_end_node->nxt = currNode->head;
      currNode->head->key = curr_linking_node->key;
      currNode->head = nullptr;

      left_linking_node->nxt = curr_linking_node->nxt;
      delete curr_linking_node;

      --(currNode->parentNode->currenNoOfKeys);
      leftNode->currenNoOfKeys += (currNode->currenNoOfKeys + 1);

      updateParent(leftNode);
      if(currNode->parentNode->isRoot and currNode->parentNode->currenNoOfKeys == 0){
         leftNode->parentNode = nullptr;
         leftNode->linking_node = nullptr;
         leftNode->isRoot = 1;
         root = leftNode;
         delete currNode;
         return;
      }
      delete currNode;
      balanceIntermediateNode(leftNode->parentNode);
   }

   void leftReDestributeAtIntermediate(Node* leftNode, Node* currNode){
      node* node_to_shift = end_node_of_Node(leftNode);
      node* new_left_end_node = getLeft(leftNode, node_to_shift);
      
      currNode->head->key = currNode->linking_node->key;
      currNode->linking_node->key = node_to_shift->key;

      node_to_shift->nxt = currNode->head;
      new_left_end_node->nxt = nullptr;
      currNode->head = node_to_shift;
      currNode->head->key = -1;

      ++(currNode->currenNoOfKeys);
      --(leftNode->currenNoOfKeys);
      updateParent(currNode);
   }

   void rightReDestributeAtIntermediate(Node* rightNode, Node* currNode){
      node* node_to_shift = rightNode->head;
      node* curr_Node_end_node = end_node_of_Node(currNode);
      node* right_Node_start_node = rightNode->head->nxt;
      
      curr_Node_end_node->nxt = node_to_shift;
      node_to_shift->key = rightNode->linking_node->key;
      node_to_shift->nxt = nullptr;

      rightNode->head  = right_Node_start_node;
      rightNode->linking_node->key = rightNode->head->key;
      rightNode->head->key = -1;

      ++(currNode->currenNoOfKeys);
      --(rightNode->currenNoOfKeys);
      updateParent(currNode);
   }


   node* end_node_of_Node(Node* BTreeNode){
      node* curr = BTreeNode->head;
      while (curr->nxt)
      {
         curr = curr->nxt;
      }
      return curr;
   }

   node* getLeft(Node* BTreeNode, node* curr){

      if(BTreeNode->head == curr) return nullptr;
      node* leftPtr = BTreeNode->head;
      while (leftPtr->nxt != curr)
      {
         leftPtr = leftPtr->nxt;
      }
      return leftPtr;
   }

   void printNode(Node* BTreeNode) {
      // cerr << "{ " << BTreeNode->currenNoOfKeys <<  "  } "; 
      // int selfId = BTreeNode->id;
      // int parentId = BTreeNode->parentNode ? BTreeNode->parentNode->id : 0;
      // cerr << "{ " << "s:" << selfId << " p:" << parentId <<  " } "; 
      node* curr = BTreeNode->head->nxt;
      cerr << "[ ";
      while (curr) {
         cerr << curr->key << " ";
          curr = curr->nxt;
      }
      cerr << "]";
      
   }

  void printTree() {
   if (!root) return;

   queue<Node*> q;
   q.push(root);

   while (!q.empty()) {
       int sz = q.size();
       while (sz--) {
           Node* currNode = q.front();
           q.pop();

           printNode(currNode);
           cerr << "  ";

           if (!currNode->isLeaf) {
               node* curr = currNode->head;
               while (curr) {
                   if (curr->child)
                       q.push((Node*)curr->child);
                   curr = curr->nxt;
               }
           }
       }
       cerr << "\n";
   }
  }
};


static bool isPrime(int n) {
   if (n < 2) return false;
   if (n == 2) return true;
   if (n % 2 == 0) return false;
   for (int i = 3; i * i <= n; i += 2)
       if (n % i == 0) return false;
   return true;
}

vector<int> getJumbledPrimes(int count) {
   vector<int> primes;
   primes.reserve(count);

   int x = 2;
   while (primes.size() < count) {
       if (isPrime(x))
           primes.push_back(x);
       ++x;
   }

   static mt19937 rng(random_device{}());
   shuffle(primes.begin(), primes.end(), rng);

   return primes;
}

int main() {

   BPTREE tree;

   


   // vector<int> keys{
   //    97, 13, 173, 2, 151, 43, 109, 191, 31, 83,
   //    229, 5, 167, 73, 127, 19, 197, 59, 101, 29,
   //    223, 7, 139, 11, 181, 41, 211, 67, 149, 37,
   //    103, 23, 157, 3, 193, 71, 131, 17, 199, 47,
   //    79, 53, 89, 61, 137, 107, 163, 179, 227, 113
   // };

   // vector<int> keys;
   // for(int i=1; i<=1000; i++) keys.push_back(i);

   vector<int> keys = getJumbledPrimes(5000);
  
   for (int k : keys) {
       Record* r = new Record{k, "rec_" + to_string(k)};
       tree.Insert(k, r);

      //  cerr << "\nAfter inserting " << k << ":\n";
      //  tree.printTree();
      //  cerr << "--------------------------" ;
      //  cerr << endl;
   }
   cerr << "-------------FINAL TREE---------------" << endl;
   tree.printTree();   

   int cntr = 0;
   for (int k : keys) {
      tree.deleteKey(k);

      if(cntr == 49){
      cerr << "\nAfter deleting " << k << ":\n";
      tree.printTree();
      cerr << "--------------------------\n";
      }
      cntr = (cntr + 1)%50;
  }

  cerr << "hello\n";
   return 0;
}
