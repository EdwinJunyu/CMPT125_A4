#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "assignment4.h"

/* Question 1 */

int queue_size(queue_t* q) {
  queue_t* temp = queue_create(q);
  int cnt = 0;
  int len = 0;
  int size = 0;
  int temp = 0; // record the future value of dequeue 

  queue_t* temp_q = queue_create(); //create a new empty queue
  // Dequeue each element and then enqueue it
  while (!queue_is_empty(q))
  {
    temp = dequeue(q); //record dequeue value every loops
    enqueue(temp_q,temp); 
    cnt++;
  }
  // Restore the original queue
  while (!queue_is_empty(temp_q))
  {
    temp = dequeue(temp_q);
    enqueue(q,temp);
  }
  //free memory
  queue_free(temp_q);
  return cnt;
}

bool queue_equal(queue_t* q1, queue_t* q2) {
    if (queue_size(q1) != queue_size(q2)) //if the size not equal, the queue can not equal
        return false;
    //In order to keep the same state as beginning, just create two empty queues. 
    queue_t* temp1 = queue_create();
    queue_t* temp2 = queue_create();
    bool equal = true; // set up the program status

    while (!queue_is_empty(q1)) {
        int x = dequeue(q1);
        int y = dequeue(q2);
        enqueue(temp1, x);
        enqueue(temp2, y);
        //Comparing the pop value everytime
        if (x != y) equal = false;
    }

    // Restore the original queue
    while (!queue_is_empty(temp1)) {
        int x = dequeue(temp1);
        int y = dequeue(temp2);
        enqueue(q1, x);
        enqueue(q2, y);
    }
    //free memory before program stop
    queue_free(temp1);
    queue_free(temp2);
    return equal;
}


/* Question 2 */

BTnode_t* find(BTnode_t* root, bool (*pred)(int)) {
  // implement me
  if (root == NULL) return NULL; // base case
  if (pred(root->value)) return root; //check current node
  // search left sub tree
  BTnode_t* leftResult = find(root->left, pred);
  if (leftResult != NULL) return leftResult;

  // right sub tree
  return find(root->right, pred);
}


void map(BTnode_t* root, int (*f)(int)) {
  // implement me
  if (root == NULL) return;
  root->value=f(root->value); //Apply f() to the value of the current node
  map(root->left, f); //left sub tree;
  map(root->right, f); // right sub tree;
}

/* Question 3 */

BTnode_t* next_inorder(BTnode_t* node) {
  // implement me
  if (node == NULL) return NULL;

  // if right sub tree exist
  if (node->right != NULL) {
      BTnode_t* cur = node->right;
      while (cur->left != NULL)
          cur = cur->left;
      return cur;
  }

  // Otherwise back to the first node
  BTnode_t* parent = node->parent;
  while (parent != NULL && parent->right == node) {
      node = parent;
      parent = parent->parent;
  }

  return parent;  // the last node
}
