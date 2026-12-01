#include <iostream>
#include <set>
#include <string>
#include <fstream>
#include <vector>


class Solution {
   public:
      int solve_part1(std::string filename) 
      {
         std::ifstream f(filename);
         if (!f.is_open())
         {
            return 1;
         }


         std::string s;
         std::vector<int> counts(1000, 0);
         std::set<int> indexes;

         while (std::getline(f, s))
         {
            int num = std::stoi(s);
            counts[num]++;
            indexes.insert(num);
         }

         int a = 0, b = 0, c = 0;
         int count_a = 0, count_b = 0, count_c = 0;
         for (const int &i: indexes)
         {
            if (counts[i] > count_a) {
               count_b = count_a;
               b = a;
               a = i;
               count_a = counts[i];
            } else if (counts[i] > count_b) {
               count_c = count_b;
               c = b;
               b = i;
               count_b = counts[i];
            } else if (counts[i] > count_c) {
               c = i;
               count_c = counts[i];
            }
         }

         std::cout << a << " " << b << " " << c << "\n";
         std::cout << a*b*c << "\n";
         return a*b*c;
      }
      
      int solve_part2(std::string filename) 
      {
         std::ifstream f(filename);
         if (!f.is_open())
         {
            return 1;
         }


         std::string s;
         std::vector<int> counts(1000, 0);
         std::set<int> indexes;

         while (std::getline(f, s))
         {
            int num = std::stoi(s);
            counts[num]++;
            indexes.insert(num);
         }

         int a = 0, b = 0, c = 0;
         int count_a = 1000, count_b = 1000, count_c = 1000;
         for (const int &i: indexes)
         {
            if (counts[i] < count_a) {
               count_b = count_a;
               b = a;
               count_a = counts[i];
               a = i;
            } else if (counts[i] < count_b) 
            {
               count_c = count_b;
               c = b;
               count_b = counts[i];
               b = i;
            } else if (counts[i] < count_c) 
            {
               c = i;
               count_c = counts[i];
            }
         }

         std::cout << a << " " << b << " " << c << "\n";
         std::cout << a*b*c << "\n";
         return a*b*c;
      }

};

int main() 
{
   Solution solution;
   std::string filename1 = "input/day1_example.txt";
   std::string filename2 = "input/day1_input.txt";
   solution.solve_part1(filename1);
   solution.solve_part1(filename2);
   solution.solve_part2(filename1);
   solution.solve_part2(filename2);

   return 0;
}
