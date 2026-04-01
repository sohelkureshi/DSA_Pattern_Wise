// You are given an integer target and an array arr[]. You have to find number of pairs in arr[] which sums up to target. It is given that the elements of the arr[] are in sorted order.
// Note: pairs should have elements of distinct indexes. 
//   -------------------TWO SUM ||  ----------- https://www.geeksforgeeks.org/problems/pair-with-given-sum-in-a-sorted-array4940/1

#include <bits/stdc++.h>
using namespace std;

int countPairs(vector<int>& arr, int target) {

    int n = arr.size();

    // Two pointers: start and end // REMEMBER not --> first and second index it will behave as brute force
    int left = 0, right = n - 1;

    int count = 0; // store number of valid pairs

    while (left < right) {

        int sum = arr[left] + arr[right];

        if (sum == target) {

            // Found a valid pair
            count++;

            // Move both pointers to look for next pair
            left++;
            right--;
        }
        else if (sum < target) {
            // Need bigger sum → move left forward
            left++;
        }
        else {
            // Need smaller sum → move right backward
            right--;
        }
    }

    return count;
}


// Given an array arr[] and an integer target, determine if there exists a triplet in the array whose sum equals the given target.
// Return true if such a triplet exists, otherwise, return false.
//  ------------------ 3SUM -------  https://www.geeksforgeeks.org/problems/triplet-sum-in-array-1587115621/1



bool hasTriplet(vector<int>& arr, int target) {

    int n = arr.size();

    // Step 1: Sort the array
    // WHY? So we can use two pointer approach
    sort(arr.begin(), arr.end());

    // Step 2: Fix one element and solve 2Sum for rest
    for (int i = 0; i < n - 2; i++) {

        // Two pointers for remaining part
        int left = i + 1;
        int right = n - 1;

        while (left < right) {

            int sum = arr[i] + arr[left] + arr[right];

            if (sum == target) {
                // Found a valid triplet
                return true;
            }
            else if (sum < target) {
                // Need bigger sum → move left forward
                left++;
            }
            else {
                // Need smaller sum → move right backward
                right--;
            }
        }
    }

    // No triplet found
    return false;
}


// Given an array arr[] containing only 0s, 1s, and 2s. Sort the array in ascending order.
// Note: You need to solve this problem without utilizing the built-in sort function.
//   -------------------Sort 0s, 1s and 2s  ------------ https://www.geeksforgeeks.org/problems/sort-an-array-of-0s-1s-and-2s4231/1
// IMPORTANT :- called Dutch National Flag Algorithm (uses 3 POINTERs )



void sortColors(vector<int>& arr) {

    int low = 0;              // next position for 0
    int mid = 0;              // current element
    int high = arr.size() - 1; // next position for 2
     /*
        Array is divided into 4 regions:

        0 → low-1        : all elements are 0
        low → mid-1      : all elements are 1
        mid → high       : unknown elements (we are processing this part)
        high+1 → end     : all elements are 2
    */

    // Loop until mid crosses high
    while (mid <= high) {

        if (arr[mid] == 0) {
            // WHAT: place 0 at correct position
            // HOW: swap with low index
            swap(arr[low], arr[mid]);

            // WHY: 0 should go to beginning
            low++;
            mid++;
        }
        else if (arr[mid] == 1) {
            // WHAT: 1 is already in correct middle region
            // WHY: no need to move
            mid++;
        }
        else {
            // arr[mid] == 2

            // WHAT: place 2 at correct end position
            // HOW: swap with high index
            swap(arr[mid], arr[high]);

            // WHY: 2 should go to end

            high--;

            // IMPORTANT: do NOT move mid here
            // because swapped element needs to be checked
        }
    }
}

// You are given an array arr[] of non-negative integers. You have to move all the zeros in the array to the right end while maintaining the relative order of the non-zero elements. 
// The operation must be performed in place, meaning you should not use extra space for another array
//   ------------------- Move All Zeroes to End  ------------ https://www.geeksforgeeks.org/problems/move-all-zeroes-to-end-of-array0751/1



void moveZeroes(vector<int>& arr) {

    int n = arr.size();

    // j will point to position where next non-zero should be placed
    int j = 0;

    // Traverse array using i
    for (int i = 0; i < n; i++) {

        if (arr[i] != 0) {

            // WHAT: place non-zero at correct position
            // HOW: swap current element with j position
            swap(arr[i], arr[j]);

            // WHY: we want all non-zero elements at front
            // while keeping their order same

            j++; // move j to next position
        }
    }
}

// Given an array arr[] of non-negative integers, where each element arr[i] represents the height of the vertical lines, find the maximum amount of water that can be contained between any two lines, together with the x-axis.
// Note: In the case of a single vertical line it will not be able to hold water.
//   -------------------Container With Most Water ------------ https://www.geeksforgeeks.org/problems/container-with-most-water0535/1



int maxWater(vector<int>& height) {

    int left = 0;                  // start pointer
    int right = height.size() - 1; // end pointer

    int maxWater = 0; // store maximum result

    while (left < right) {

        // Calculate current water
        int water = (right - left) * min(height[left], height[right]);

        // Update maximum answer
        maxWater = max(maxWater, water);

        // Move the smaller height pointer
        // WHY? Because larger one cannot help increase height
        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }

    return maxWater;
}


// Given an array arr[] with non-negative integers representing the height of blocks.
// If the width of each block is 1, compute how much water can be trapped between the blocks during the rainy season
//   -------------------TRAPPING RAIN WATER ------------ https://www.geeksforgeeks.org/problems/trapping-rain-water-1587115621/1
//solution : https://www.youtube.com/watch?v=uLCmHMPQo2M

int trap(vector<int>& height) {

    int n = height.size();

    // Two pointers: one from left, one from right
    int left = 0, right = n - 1;

    // These will store the maximum height seen so far from left and right
    int leftMax = 0, rightMax = 0;

    // Final answer: total trapped water
    int water = 0;

    // Loop until both pointers meet
    while (left < right) {

        // We always process the smaller height side
        // WHY? Because water depends on the smaller boundary
        if (height[left] < height[right]) {

            // If current height is greater than leftMax,
            // update leftMax (new boundary found)
            if (height[left] >= leftMax) {
                leftMax = height[left];
            } 
            else {
                // Otherwise, water can be stored here
                // HOW? leftMax - current height
                water += leftMax - height[left];
            }

            // Move left pointer forward
            left++;
        } 
        else {

            // Same logic for right side

            // If current height is greater than rightMax,
            // update rightMax
            if (height[right] >= rightMax) {
                rightMax = height[right];
            } 
            else {
                // Water stored = rightMax - current height
                water += rightMax - height[right];
            }

            // Move right pointer backward
            right--;
        }
    }

    // Return total trapped water
    return water;
}


