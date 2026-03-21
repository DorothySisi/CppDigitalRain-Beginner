#include <iostream>
using namespace std;

/*
 * 模板模式
	* 什么是模板模式
		模版方法是一种行为设计模式，它在基类中定义了一个算法的框架,
		允许子类在不修改结构的情况下重写算法的特定步骤。
	* 为什么使用模板模式
		在抽象类中统一操作步骤，并规定好接口，让子类实现接口。
		这样可以把各个具体的,子类和操作步骤接耦合。
		你只希望客户端扩展某个特定算法步骤，而不是整个算法或其结构时，可使用模板方法模式。
		当多个类的算法除一些细微不同之外几乎完全一样时， 你可使用该模式。
		但其后果就是，只要算法发生变化，你就可能需要修改所有的类。
	* 模板模式实现步骤
		1.提供一个抽象类	:负责规定好接口，让子类实现接口，定义一个模板方法
		2.提供具体实现子类	:实现抽象类的抽象接口即可
*/

//造对象
class MakeObject
{
public:
	virtual void makeHead() = 0;
	virtual void makeBody() = 0;
	virtual void Garb() = 0;
	void make()
	{
		makeHead();
		makeBody();
		Garb();
	}
};

class MakeGirlFriend : public MakeObject
{
public:
	void makeHead()
	{
		cout << "制作女朋友的头部" << endl;
	}
	void makeBody()
	{
		cout << "制作女朋友的身体" << endl;
	}
	void Garb()
	{
		cout << "女朋友打扮" << endl;
	}
};

class MakeBoyFriend : public MakeObject
{
public:
	void makeHead()
	{
		cout << "制作男朋友的头部" << endl;
	}
	void makeBody()
	{
		cout << "制作男朋友的身体" << endl;
	}
	void Garb()
	{
		cout << "男朋友打扮" << endl;
	}
};

//int main()
//{
//	MakeObject* pobject;
//
//	pobject = new MakeGirlFriend;
//	pobject->make();
//	delete pobject;
//
//	pobject = new MakeBoyFriend;
//	pobject->make();
//	delete pobject;
//
//	return 0;
//}