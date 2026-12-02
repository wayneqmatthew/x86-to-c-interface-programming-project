

# x86-to-c-interface-programming-project

## Comparative Execution Time:
| **Vector Size** | **x86-64 Average Time** | **C Average Time** |
|---|---|---|
| 2<sup>20</sup> | 0.003100 seconds | 0.003567 seconds |
| 2<sup>24</sup> | 0.050900 seconds | 0.060067 seconds |
| 2<sup>30</sup> | 3.497667 seconds | 4.480000 seconds |

## Short Analysis:
Overall, the table above shows that x86-64 is actually faster than C when it comes to execution time. This becomes more evident, the larger the vector size is, which the jump with around 1 second difference in 2<sup>30</sup> vector size, with the other vector size being 2<sup>20</sup> and 2<sup>24</sup> having minimal difference when it comes to time. Moreover, this proves that as the data grows exponentially or the bigger the data, the higher the difference when it comes to execution time. 

## Screenshots:
![Example Screenshot](interface-programming-project/main/screenshots/screenshot_1.png)

![Test Screenshot](interface-programming-project/main/screenshots/screenshot_2.png)

## Video:
![LBYARCH Video](https://youtu.be/-UpZ-N44Rac)

## Acknowledgements:
* https://www.geeksforgeeks.org/cpp/clock-function-in-c-c/
    - Used for the clock() function and how to use it to measure the execution time
