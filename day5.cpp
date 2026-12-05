

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

class Solution;

struct value {
   int a;  
   int b; //for replace
};

struct cmd {
   value v;
   int (Solution::*func)(value, int);
};

class Solution {

   public:

   int append(value v, int cur) 
   {
      if (cur == 0) return cur = v.a;
      std::string t = std::to_string(cur) + std::to_string(v.a);
      return std::stoi(t);
   }

   int multip(value v, int cur) 
   {
      cur *= v.a;
      return cur;
   }

   int div(value v, int cur) 
   {
      cur = cur / v.a; 
      return cur;
   }

   int oct(value v, int cur)
   {
      if(cur == 0) return cur;
      std::string rem = "";
      while (cur > 0) 
      {
         rem += std::to_string(cur % 8);
         cur /= 8;
      }

      std::reverse(rem.begin(), rem.end());
      return std::stoi(rem);
   }

   int replace(value v, int cur)
   {
      if (cur % 10 == cur) 
      {
         return v.a == cur ? v.b : cur;
      }
      std::string t, from, to;
      t = std::to_string(cur);
      from = std::to_string(v.a), to = std::to_string(v.b);

      size_t p = 0;
      while((p = t.find(from, p)) != std::string::npos)
      {
         t.replace(p, from.length(), to);
         p += to.length();
      }
      
      return std::stoi(t);
   }

   int bksp(value v, int cur)
   {
      if (cur == 0 || cur % 10 == cur) 
      {
         return 0;
      }
      std::string t = std::to_string(cur);
      t = t.substr(0, t.length()-1);
      return std::stoi(t);
   }

   std::vector<cmd>   appends;    // [A], 0 -> [A]
   std::vector<cmd>   others;     // all the others

   std::set<int> values;

   public:
   
   void load_commands(std::string line) 
   {
      appends.clear();
      others.clear();
      values.clear();
      size_t st = 0;
      while ((st = line.find('[', st)) != std::string::npos)
      {
         size_t end = line.find(']', st);
         size_t p = 0;
         if (end == std::string::npos) break;

         std::string c = line.substr(st + 1, end - st - 1); 

         if (c[0] == '*') {
            cmd t = {
               .v = {.a = std::stoi(c.substr(1, c.length()-1))},
               .func = &Solution::multip,
            };
            others.push_back(t);
         } else if (c[0] == '/') 
         {
            cmd t = {
               .v = {.a = std::stoi(c.substr(1, c.length()-1))},
               .func = &Solution::div,
            };
            others.push_back(t);
         } else if ((p = c.find('-', p)) != std::string::npos) // A->B
         {
            cmd t = {
               .v ={ 
                  .a = std::stoi(c.substr(0, p)),
                  .b = std::stoi(c.substr(p + 2))
                },
               .func = &Solution::replace,
            };
            others.push_back(t);
            appends.push_back(t);

         } else if (c.find("oct") != std::string::npos)
         {
            cmd t = {
               .func = &Solution::oct
            };
            others.push_back(t);
         } else if (c.find("bksp") != std::string::npos) {
            cmd t = {
               .func = &Solution::bksp
            };
            others.push_back(t);
         } else {
            cmd t = {
               .v = {
                  .a = std::stoi(c.substr(0, p)),
               },
               .func = &Solution::append
            };
            appends.push_back(t);
            others.push_back(t);
         }
         st = end + 1;
      }
   }

   // DYNAMIC APPROACH FOR <3 COMMANDS 
   void apply_second_cmd(int cur)
   {
      if (cur == 0) return;
      for (int i = 0; i < others.size(); i++)
      {
         int p = (this->*others[i].func)(others[i].v, cur);
         values.emplace(p);
         apply_third_cmd(p);
      }
   }

   void apply_third_cmd(int cur)
   {
      if (cur == 0) return;
      for (int i = 0; i < others.size(); i++)
      {
         int p = (this->*others[i].func)(others[i].v, cur);
         values.emplace(p);
      }
   }

   void solve_part1() 
   {
      int cur = 0;
      int step = 2, total = 0;

      for (int i = 0; i < appends.size(); i++)
      {   
         cur = 0;
         cur = (this->*appends[i].func)(appends[i].v, cur);
         values.emplace(cur);
         
         apply_second_cmd(cur);
      }

      for (const auto& v: values)
      {
         total += v;
      }

      std::cout << "part 1: " << total << "\n";
   }

   // RECURSIVE APPROACH FOR ANY NUMBER OF COMMANDS
   void recursive(int cur)
   {
      if (cur > 9999) return; 

      for (int i = 0; i < others.size(); i++)
      {
         int p = (this->*others[i].func)(others[i].v, cur);
         if (values.find(p) != values.end()) continue;
         if (p <= 9999) 
            values.emplace(p);
         recursive(p);

      }
   }

   void solve_part2() 
   {
      int cur = 0;
      int step = 2, total = 0;

      for (int i = 0; i < appends.size(); i++)
      {   
         cur = 0;
         cur = (this->*appends[i].func)(appends[i].v, cur);
         recursive(cur);
         values.emplace(cur);
      }

      for (const auto& v: values)
      {
         total += v;
      }
      std::cout << "part 2: " << total << "\n";

   }

};


int main()
{
   std::fstream file("input/day5_input.txt");
   if (!file.is_open()) return 1;
   
   Solution sol;
   std::string str;
   while (std::getline(file, str)){
      sol.load_commands(str);
      sol.solve_part1();
      sol.load_commands(str);
      sol.solve_part2();
   }
   return 0;
}
