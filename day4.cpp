#include <fstream>
#include <string>
#include <iostream>
#include <unordered_map>
#include <vector>

struct el {
   char c;
   int pos;
};

class Solution 
{
   
   public:
      int process_string(std::string str)
      {
         int count = 0;

         std::vector<el>  elem;
         std::vector<int> pos;

         for (int i = 0; i < str.length(); i++)
         {
            if (str[i] != '?') {
               elem.push_back({str[i], i});
               pos.push_back(i);
            }
         }

         bool flag;
         int step = 1;
         while(step < str.length())
         {
            flag = 1;
            std::vector<char> taken(step, '?');
            for (const int& p: pos) 
            {
               int t = p % step;
               if (taken[t] != '?' && taken[t] != str[p]) 
               {
                  flag = 0;
                  break;
               }
               taken[t] = str[p];
            }
            if (flag) break;
            step++;
         }

         return step;
      }

};

int solve_part2()
{
   Solution sol;
   std::fstream file("input/day4_input.txt");

   if (!file.is_open()) return 1;

   std::string str, res = "";
   int total = 0;
   while(std::getline(file, str)) {
      res += str;
   }

   total = sol.process_string(res);

   std::cout << total << "\n";

   return total;
}

int solve_part1()
{
   Solution sol;
   std::fstream file("input/day4_input.txt");

   if (!file.is_open()) return 1;

   std::string str;
   int total = 0;
   while(std::getline(file, str)) {
      total += sol.process_string(str);
   }
   std::cout << total << "\n";

   return total;
}


int main() 
{
   solve_part1();
   solve_part2();

   return 0;
}
