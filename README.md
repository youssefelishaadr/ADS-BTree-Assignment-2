\# ADS-Assignment-2-



\## Part 7: Edge Cases

\# Case 1: 10 10 10 10



\# What happens?

Only the first value (10) is inserted into the tree. All subsequent duplicate values are ignored because the program checks if the key already exists before inserting.



\# Is the tree still balanced?

Yes, the tree remains perfectly balanced. Since duplicates are not inserted, no extra nodes are created and no unnecessary splits occur.



\# Case 2: 10 20 30 40



\# What happens when inserting into a full root?

When inserting values in this order:



The root node eventually becomes full (contains the maximum number of keys).

When attempting to insert another value, the root is split.

The middle key moves up and becomes the new root.

Two child nodes are created from the split.

The tree height increases by one level.



This ensures that the tree remains balanced.



\## Part 10: Concept Questions

\# 1. Why is a 2-3-4 Tree a special case of B-Tree?



A 2-3-4 Tree is a special case of a B-Tree of order 4, meaning each node can contain between 1 and 3 keys and have up to 4 children. It follows all B-Tree properties but with a fixed maximum degree.



\# 2. Maximum number of children?



The maximum number of children in a 2-3-4 Tree is 4.



\# 3. Explain split operation



When a node becomes full:



The middle key is moved up to the parent node.

The remaining keys are divided into two separate nodes (left and right).

If the root is split, a new root is created and the tree height increases.

This operation maintains balance in the tree.



\# 4. Complexity of insertion?



The time complexity of insertion in a 2-3-4 Tree is O(log n) because the tree remains balanced and operations depend on the height of the tree.



\## README Questions

\# 1. Why is saving only keys not enough?



Saving only the keys is not enough because the structure of the tree (parent-child relationships) is essential for reconstruction. Without this structure, it is impossible to rebuild the exact same tree.



\# 2. How do you distinguish node types in serialization?



Node types are distinguished using a boolean flag:



true indicates a leaf node

false indicates an internal node



This allows the program to correctly rebuild the tree structure during restoration.



\# Extra Challenge Analysis



For this part, I tested the tree using the input:



100 90 80 70 60 50 40 30 20 10



This is a descending order input, which is usually considered a worst-case scenario for many tree structures like binary search trees, because it can lead to a skewed (unbalanced) tree.



However, in the case of a 2-3-4 Tree, the behavior is different.



As the values are inserted, each new value is smaller than the previous ones, so the insertion always happens toward the leftmost side of the tree. This causes the leftmost nodes to fill up quickly, which triggers multiple split operations early on.



When a node becomes full, it is split, and the middle key moves up to the parent. In some cases, this can propagate all the way to the root, causing the height of the tree to increase.



Even though many splits occur, especially in the beginning, the tree remains balanced at all times. This is one of the main advantages of B-Trees. Instead of becoming skewed, the tree reorganizes itself and distributes keys across multiple nodes.



As more elements are inserted, the tree grows in height gradually. For this input size, the final height is small (around 2–3 levels), which is consistent with logarithmic growth.



In conclusion, even with a worst-case insertion order, the 2-3-4 Tree maintains its balance. The number of splits increases compared to random input, but the overall performance remains efficient with O(log n) insertion time.



