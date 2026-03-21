#include <iostream>
#include <string>
#include <stack>
#include <map>
using namespace std;

/*
* 解释器模式
	* 什么是解释器模式
		解释器模式是属于行为型模式，它提供了评估语言的语法或表达式的方式，
		这种模式实现了一个表达式接口，该接口解释一个特定的上下文。
		这种模式被用在 SQL解析、符号处理引擎等。
	* 为什么使用解释器模式
		在软件开发中，会遇到有些问题多次重复出现，而且有一定的相似性和规律性。
		如果将它们归纳成一种简单的语言，那么这些问题实例将是该语言的一些句子，
		这样就可以用"编译原理“中的解释器模式来实现了。
		虽然使用解释器模式的实例不是很多，但对于满足以上特点。
		且对运行效率要求不是很高的应用实例，如果用解释器模式来实现，其效果是非常好的
	* 解释器模式实现步骤
		1.提供一个解释器上下文环境类		:用来存储解释器的上下文环境，比如需要解释的文法，
											 一般用来传递被所有解释器共享的数据

		2.提供一个解释器抽象类				:定义解释器的接口，约定解释器的解释操作

		3.提供一个终结符解释器的具体实现类	:用来实现语法规则中和终结符相关的操作

		4.提供一个非终结符解释器			:用来实现语法规则中非终结符相关的操作，
											 通常一个解释器对应一个语法规则，可以包含其他解释器
*/

//抽象表达式
class Expression
{
	public:
		virtual int Interpret(map<string,int>& var) = 0;
};

//变量解析器
class VarExpression : public Expression
{
	public:
		VarExpression(string key):Key(key) {}
		int Interpreter(map<string, int>& var)
		{
			return var[Key];
		}
	protected:
		string Key;
};

//运算符解析器

//抽象父类
class SymbolExpression :public Expression
{
protected:
	Expression* left;
	Expression* right;
public:
	SymbolExpression(Expression* left, Expression* right):left(left), right(right) {}
	Expression* GetLeft(){return left;}
	Expression* GetRight(){return right;}
};

//具体子类
//加法解析器
class AddExpression :public SymbolExpression
{
	public:
		AddExpression(Expression* left, Expression* right):SymbolExpression(left, right) {}
		int Interpret(map<string, int>& var)
		{
			return left->Interpret(var) + right->Interpret(var);
		}
};

//减法解析器
class SubExpression :public SymbolExpression
{
public:
	SubExpression(Expression* left, Expression* right) :SymbolExpression(left, right) {}
	int Interpret(map<string, int>& var)
	{
		return left->Interpret(var) - right->Interpret(var);
	}
};

//封装调用接口
class Calculator
{
private:
	Expression* expression;
public:
	Calculator(string expstr)
	{
		expression = NULL;
		stack<Expression*> stkexp;
		Expression* left = NULL;
		Expression* right = NULL;
		for (int i = 0; i < expstr.length(); i++)
		{
			switch (expstr[i])
			{
				case '+':
					//从栈中取出左操作数
					left = stkexp.top();
					stkexp.pop();
					//从栈中取出右操作数
					right = new VarExpression(expstr.substr(++i, 1));
					//将新的结果存入栈
					stkexp.push(new AddExpression(left, right));
					break;

				case '-':
					//从栈中取出左操作数
					left = stkexp.top();
					stkexp.pop();
					//从栈中取出右操作数
					right = new VarExpression(expstr.substr(++i, 1));
					//将新的结果存入栈
					stkexp.push(new SubExpression(left, right));
					break;

				default:
					stkexp.push(new VarExpression(expstr.substr(i, 1)));
					break;
			}
		}
		//栈中保存就是最终语法树的根
		if (!stkexp.empty())
		{
			expression = stkexp.top();
			stkexp.pop();
		}
	}
	int Run(map<string, int>& var)
	{
		return(expression == NULL)?0:expression->Interpret(var);
	}
};

int main()
{
	string expstr = "a+b-c";
	map<string, int>var;
	var["a"] = 10;
	var["b"] = 50;
	var["c"] = 20;
	Calculator cal(expstr); 
	cout << cal.Run(var) << endl;

	return 0;
}