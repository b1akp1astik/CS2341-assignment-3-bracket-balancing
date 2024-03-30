# Assignment 3: Answers

**Complete this document, commit your changes to Github and submit the repository URL to Canvas.** Keep your answers short and precise.

Your Name: Harley Gribble

Used free extension: [ ] 24 hrs or [ ] 48 hrs

[x] Early submission (48 hrs)

[x] Bonus work. Describe: +2: Checks for comments, strings, and chars, +2: check clang source code, +3: function call stack implementation

Place [x] for what applies.


## Answers
1. How long did the program take to check all three test files with each version?  Describe what differences in run time you expect for your implementation (use Big-O notation).

   > My array stack bracket checker took 0.68 milliseconds to check all three test files in test_data with bad taking 0.33 milliseconds, difficult taking 0.17 seconds, and good taking 0.14 milliseconds. My list stack bracket checker took 1.27 milliseconds to check all three test files in test_data with bad taking 0.5 milliseconds, difficult taking 0.4 milliseconds, and good taking 0.34 milliseconds. The algorithm and stack implementations are identical so the only timing differences come from the use of a list vs an array. The big O notation of my array stack bracket checker is O(n) and the big O notation of my list stack bracket checker is O(n)

2. Discuss the difference in memory usage based on **your** implementation.

   > The only use of the heap and dynamic memory in my implementation is present in the DSList class. The implementations for both the array stack and dslist stack and the bracket checker and main for each are otherwise identical. My array has a limit of 9999 items on the stack and that memory is stored on the function call stack. My DSlist properly incorporates the rule of 3 including proper destructor functions and deletes for nodes, all my other classes do not use the rule of three and use default deletes due to not using dynamic memory. My array stack also has a fixed memory size of 9999 elements which may be unnecessarily large depending on the data being analyzed while my list stack has a dynamic size that will always be as large or small as necessary. The other difference is the array is stored in contiguous memory locations on the stack versus a list which is stored in non contiguous memory locations on the heap.

3. Which version would you use in practice. Why?

   > My array stack operates faster with less nested brackets so it would be the default choice but if I expected to need more than 9999 items or a lot of nested brackets in my stack I would have to use the list stack. If memory was an issue the 9999 element array could be seen as an issue that may need to be considered as well. Ultimately the function call stack recursive function version was the fastest.

4. Make sure that your stack implementations does not have memory leaks.

   ```
==51735== Memcheck, a memory error detector
==51735== Copyright (C) 2002-2017, and GNU GPL'd, by Julian Seward et al.
==51735== Using Valgrind-3.18.1 and LibVEX; rerun with -h for copyright info
==51735== Command: ./check_brackets_array test_data/DSVector_bad.h test_data/DSVector_difficult.h test_data/DSVector_good.h
==51735== 
<test_data/DSVector_bad.h>: Unexpected '}' at line 179
test_data/DSVector_bad.hCheck failed (this took 43.0969 milliseconds)
<test_data/DSVector_difficult.h>: OK
test_data/DSVector_difficult.hCheck successful (this took 11.1671 milliseconds)
<test_data/DSVector_good.h>: OK
test_data/DSVector_good.hCheck successful (this took 7.18972 milliseconds)
Checking all files took 81.2212 milliseconds
==51735== 
==51735== HEAP SUMMARY:
==51735==     in use at exit: 0 bytes in 0 blocks
==51735==   total heap usage: 11 allocs, 11 frees, 99,802 bytes allocated
==51735== 
==51735== All heap blocks were freed -- no leaks are possible
==51735== 
==51735== For lists of detected and suppressed errors, rerun with: -s
==51735== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)

==52669== Memcheck, a memory error detector
==52669== Copyright (C) 2002-2017, and GNU GPL'd, by Julian Seward et al.
==52669== Using Valgrind-3.18.1 and LibVEX; rerun with -h for copyright info
==52669== Command: ./check_brackets_list test_data/DSVector_bad.h test_data/DSVector_difficult.h test_data/DSVector_good.h
==52669== 
<test_data/DSVector_bad.h>: Unexpected '}' at line 179
test_data/DSVector_bad.hCheck failed (this took 41.8565 milliseconds)
<test_data/DSVector_difficult.h>: OK
test_data/DSVector_difficult.hCheck successful (this took 9.04179 milliseconds)
<test_data/DSVector_good.h>: OK
test_data/DSVector_good.hCheck successful (this took 5.11666 milliseconds)
Checking all files took 76.4812 milliseconds
==52669== 
==52669== HEAP SUMMARY:
==52669==     in use at exit: 0 bytes in 0 blocks
==52669==   total heap usage: 639 allocs, 639 frees, 117,386 bytes allocated
==52669== 
==52669== All heap blocks were freed -- no leaks are possible
==52669== 
==52669== For lists of detected and suppressed errors, rerun with: -s
==52669== ERROR SUMMARY: 0 errors from 0 contexts (suppressed: 0 from 0)
   ```

5. Did you attempt any bonuses? If so, please give a brief description of what you did.

   > Yes, my algorithms check for comments and string and char defenitions. If a // is found the rest of line is ignored. if a ", ' , or /* is found it ignores all until finding the corresponding closing ", ', or */.
   I created a recursive function call stack version of algorithm in main_recursive.
   I checked the clang source code using a directory iterator in main_clang with both my array stack and list stack. Checking all files with list stack took 892.70 milliseconds. Checking all files with array stack took 976.47 milliseconds. The difference was 83.77 ms. This shows that with larger amounts of data and more nested brackets my list stack becomes faster than my array, which tested faster on the test_data files.