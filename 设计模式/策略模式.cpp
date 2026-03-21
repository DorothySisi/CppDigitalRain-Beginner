#include <iostream>
using namespace std;

/*
 * 策略模式
	* 什么是策略模式
		策略模式是一种行为设计模式，它能让你定义一系列算法，
		并将每种算法分别放入独立的类中， 以使算法的对象能够相互替换
	* 为什么使用策略模式
		策略模式让你能够将对象关联至可以不同方式执行特定子任务的不同子对象，
		从而以间接方式在运行时更改对象行为。
		策略模式让你能将不同行为抽取到一个独立类层次结构中，
		并将原始类组合成同一个， 从而减少重复代码。
		策略模式让你能将各种算法的代码、 内部数据和依赖关系与其他代码隔离开来。 
		不同客户端可通过一个简单接口执行算法，并能在运行时进行切换。
		策略模式将所有继承自同样接口的算法抽取到独立类中， 因此不再需要条件语句。 
		原始对象并不实现所有算法的变体，而是将执行工作委派给其中的一个独立算法对象。
		从而解决在同一算法的不同变体中切换时避免使用多重条件判断。
	* 策略模式实现步骤
		1.提供一个抽象策略类	:定义抽象的函数算法让继承的子类实现
		2.提供具体策略类		:封装了继续相关的算法和行为，即函数的具体功能的实现
		3.提供一个策略的容器类	:根据不同策略执行不同的行为，策略由外部 环境决定
*/

//简易计算器
//抽象算法
class Stratedy
{
public:
	virtual int Execute(int left, int right) = 0;
};

//具体算法
class Add : public Stratedy
{
public:
	int Execute(int left, int right)
	{
		return left + right;
	}
};
class Sub : public Stratedy
{
public:
	int Execute(int left, int right)
	{
		return left - right;
	}
};
class Mul : public Stratedy
{
public:
	int Execute(int left, int right)
	{
		return left * right;
	}
};
class Div : public Stratedy
{
public:
	int Execute(int left, int right)
	{
		if (right == 0)
		{
			cout << "除数不能为0" << endl;
			return 0;
		}
		return left / right;
	}
};

//策略容器
class Context
{
public:
	//设置使用算法方法
	void SetStratedy(Stratedy* ps)
	{
		this->ps = ps;  
	}
	//执行算法
	int ExecuteStratedy(int left, int right)
	{
		return ps->Execute(left, right);
	}
private:
	Stratedy* ps;
};

//int main()
//{
//	Context* pcontext = new Context;
//	int left , right;
//	char Key;
//	cout << "请输入左右值:" << endl;
//	while (1)
//	{
//		cin >> left >> Key >> right;
//		switch (Key)
//		{
//		case '+':
//			pcontext->SetStratedy(new Add);
//			break;
//		case '-':
//			pcontext->SetStratedy(new Sub);
//			break;
//		case '*':
//			pcontext->SetStratedy(new Mul);
//			break;
//		case '/':
//			pcontext->SetStratedy(new Div);
//			break;
//		}
//		cout << pcontext->ExecuteStratedy(left, right) << endl;
//	}
//	return 0;
//}