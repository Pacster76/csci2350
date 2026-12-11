# Assignment 4 AI Reflection

Name: Joseph Baker

If you used AI while working on this assignment, answer these three questions.
Write one to three sentences for each. If you did not use AI, omit this file or
leave this template unchanged.

## 1 What help did you ask for

Name the tool and the class, function, or code section you asked about.

Answer: I used claude for assistance on question 2. 

## 2 What did you change

Describe one suggestion you accepted, changed, or rejected. Identify the code
and explain your decision.

Answer: 
example1:     std::ifstream file(fileName);
              std::vector<Item> items;
              std::string line;

revised1:     std::ifstream file(fileName);
              if (!file.is_open())
                throw std::runtime_error(
                    "Cannot open " + fileName);

              std::vector<Item> items;
              std::string line;   

explantion1: I assumed the file always opened, due to it always on doing on my machine, however this isn't always the case. This is a fix to make sure the is open before reading and throw the exact message from the spec.

example2:     while (std::getline(file, line))
              {
                ...
              }
revised2:     std::getline(file, line);

              while (std::getline(file, line))
              {
                ...
              }
explanation2: Went straight to the loop and forgot that line on eis "Item,Stock" The header gets read as data: a fake item named tiem with stock 0. That is the "5 times, first named item" row in the specs table. One getline before teh loop throws the header away.
## 3 What did you test

Give one check or report line, the output you expected, and the output you
obtained. Describe one code change you made after testing, or explain why no
change was needed.

Answer: Kinda already described my issues adn how I resolved them in detail in the prior question, but if i had kept the orginal code I wrote for example one if would of falied check B02 and with the revised code it now passed that check. For bug 2 it would of failed the B01 check and with revised code it now no longer has that issue.
