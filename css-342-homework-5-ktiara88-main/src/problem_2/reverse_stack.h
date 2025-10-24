#include "linked_stack.h"

// hw

template<typename T>
void reverse_stack_recursively(Stack<T> &stack) {
   if (!stack.is_empty()) {
      // take the top of the stack off to be able to push it to the bottom, and do this until the stack is empty
      T temp = stack.peek();
      stack.pop();
      reverse_stack_recursively(stack);

      // once the stack is empty, we'll be able to start recursively pushing the top of the stack to the bottom
      push_to_bottom(stack, temp);
   }
}

template<typename T>
void push_to_bottom(Stack<T> &stack, T val) {
   // if the stack has something in it, we need to recursively remove everything again so that we can push
   // our value to the bottom of the stack once it is empty
   if (!stack.is_empty()) {
      T temp = stack.peek(); // save elements that were already in the stack
      stack.pop();

      // pass in the stack and value to push to the bottom, and if the stack is empty, it'll go to the base case
      push_to_bottom(stack, val);

      // after we're done recursing, the temps get pushed down over the value that we pushed to the bottom
      stack.push(temp);

   } else {
      // this is the base case where the stack is empty and the value that we have to push to the bottom gets pushed
      stack.push(val);
   }
}
