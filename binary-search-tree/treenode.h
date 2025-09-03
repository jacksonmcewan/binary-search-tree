
#ifndef treenode_h
#define treenode_h

template<typename T>
class TreeNode {

  public:
    TreeNode( const T & = T() ){parent = nullptr, leftPtr = nullptr, rightPtr = nullptr;};
    T object;
    TreeNode<T> *parent;
    TreeNode<T> *leftPtr;
    TreeNode<T> *rightPtr;

}; // TreeNode class


#endif /* treenode_h */
