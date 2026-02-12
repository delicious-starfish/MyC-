#include <iostream>
#include <string>
#include <stack>

int get_pri(char sign){
    switch(sign){
        case '^':
            return 2;
        case '-':
        case '+':
            return 0;
        case '*':
        case '/':
            return 1;
        case '(':
            return -1;
    }
    std::cout << "错误! 未记录的新运算符号" << std::endl;
    return -1;
}
int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::string ans;

    std::stack <char> sign_s;
    std::cin >> s;

    int pointer = 0;

    while(pointer < s.size()){
        char temp = s.at(pointer);
        if(temp <= '9' && temp >= '0'){
            while(temp <= '9' && temp >= '0'){
                ans += temp;
                pointer ++;
                if(pointer >= s.size()) break;
                temp = s.at(pointer);
            }
            ans += " ";
        } else if (temp == '('){
            sign_s.push('(');
            pointer ++;
        } else if (temp == ')'){
            while(!sign_s.empty() && sign_s.top() != '('){
                ans += sign_s.top();
                ans += " ";
                sign_s.pop();
            }
            if(sign_s.empty()){
                 std::cout << "错误发生! 未关闭的括号序列" << std::endl;
                 std::cout << ans << std::endl;
                 return -1;
            } else sign_s.pop();
            pointer ++;
        } else{
            // std::cout << "Fetched sign " << temp  << " with priority " << get_pri(temp) << std::endl;
            while(!sign_s.empty() && (get_pri(temp) <= get_pri(sign_s.top())) && (temp != '^' || sign_s.top() != '^')){
                // std::cout << "Stack top element " << sign_s.top() << " with priority " << get_pri(sign_s.top()) << std::endl;
                ans += sign_s.top();
                ans += " ";
                sign_s.pop();
            }
            sign_s.push(temp);
            pointer++;
        }
    }
    while(!sign_s.empty()){
        ans += sign_s.top();
        ans += " ";
        sign_s.pop();
    }
    std::cout << ans << std::endl;

    // 计划：每次计算之后输出结果
    // 结果：结果栈里的数字+剩下的ans字符串
    std::stack <int> intermediate;
    std::stack <int> stack_for_show;

    pointer = 0;
    while(pointer < ans.size()){
        char temp = ans.at(pointer);
        if(temp == ' ') pointer ++;
        else if (temp >= '0' && temp <= '9'){
            int new_number = 0;
            while(temp >= '0' && temp <= '9'){
                new_number *= 10;
                new_number += (temp - '0');
                pointer++;
                if(pointer >= ans.size()) break;
                temp = ans.at(pointer);
            }
            intermediate.push(new_number);
            pointer++;
        } else {
            int number_behind   = intermediate.top();   intermediate.pop();
            int number_front    = intermediate.top();   intermediate.pop();
            int new_intermediate = 0;
            switch(temp){
                case '+':
                    new_intermediate = number_behind + number_front;
                    break;
                case '-':
                    new_intermediate = number_front - number_behind;
                    break;
                case '*':
                    new_intermediate = number_front * number_behind;
                    break;
                case '/':
                    new_intermediate = number_front / number_behind;
                    break;
                case '^':
                    new_intermediate = number_front;
                    for(int i = 1;i < number_behind;++ i) new_intermediate *= number_front;
                    if(number_behind == 0) new_intermediate = 1;
                    break;
            }
            intermediate.push(new_intermediate);

            // 输出当前栈内的内容
            while(!intermediate.empty()){
                stack_for_show.push(intermediate.top());
                intermediate.pop();
            }
            while(!stack_for_show.empty()){
                std::cout << stack_for_show.top() << " ";
                intermediate.push(stack_for_show.top());
                stack_for_show.pop();
            }
            pointer +=1;
            if(ans.at(pointer) == ' ') pointer += 1;
            // 输出剩余ans中的内容
            for(int i = pointer;i < ans.size(); ++ i){
                if(i == ans.size() - 1 && ans.at(i) == ' ') continue;
                std::cout << ans.at(i);
            }
            std::cout << std::endl;
        }
    }


    return 0;
}