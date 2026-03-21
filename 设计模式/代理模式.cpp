#include <iostream>
using namespace std;

/*
 * 代理模式
	* 什么是代码模式
		代理模式是构造型的设计模式之一，
		它可以为其他对象提供一 种代理以控制对这个对象的访问。 
		所谓代理，是指具有与代理元(被代理的对象)具有相同的接口的类，
		客户端必须 通过代理与被代理的目标类交互，
		而代理一般在交互的过程中(交互前后)，进行某些 特别的处理。
	* 为什么使用代理模式
		在目标对象实现的基础上,增强额外的功能操作,
		即扩展目标对象的功能.
		代理模式的作用:AOP实现，拦截器，中介，黄牛，解，专人做专事。
		AOP:面向切面编程，通过预编译方式和运行期间动态代理实现程序功能的统一维护的一种技术,
	* 代理模式实现步骤
		1.提供一个抽象主题角色:真实主题与代理主题的共同接口
		2.提供一个真实主题角色:定义了代理角色所代表的真实对象
		3.提供一个代理主题角色:含有对真实主题角色的引用
*/

//携程买票
//抽象主体
class AbstractSubject
{
public:
	virtual void buyTicket() = 0;
};

//具体主体
class User : public AbstractSubject
{
public:
	void buyTicket()
	{
		cout << "用户买票" << endl;
	}
};

//代理类
class Ctrip : public AbstractSubject
{
public:
	Ctrip(AbstractSubject* pBase)
	{
		this->pBase = pBase;  //保存基类的指针
	}
	void buyTicket()
	{
		cout << "携程买票" << endl;
	}
private:
	AbstractSubject* pBase;
};

//int main()
//{
//	AbstractSubject* pBase = new User();
//	pBase->buyTicket();
//
//	Ctrip* proxy = new Ctrip(pBase);
//	proxy->buyTicket();
//
//	return 0;
//}