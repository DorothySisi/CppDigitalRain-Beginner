#include <iostream>
using namespace std;


/*
 * 责任链模式
	* 什么是责任链模式
		责任链模式是一种行为设计模式，允许你将请求沿着处理者链进行发送。
		收到请求后，每个处理者均可对请求进行处理， 或将其传递给链上的下个处理者。
		比如有三个项目经理，顺序是A->B->C，把所有的项目都先传递给A，
		A拿到所有的项目后，把属于自己负责的项目留下来，把剩下的传递给B，
		然后B把属于自己的留下来，把不属于自己的再传递给C。
	* 为什么使用责任链模式
		该模式能将多个处理者连接成一条链。
		接收到请求后，它会“询问"每个处理者是否能够对其进行处理。
		这样所有处理者都有机会来处理请求。
		无论你以何种顺序将处理者连接成一条链，所有请求都会严格按照顺序通过链上的处理者。
		如果在处理者类中有对引用成员变量的设定方法， 你将能动态地插入和移除处理者，或者改变其顺序。
		总的来说链条式处理事情。
		工作流程化、消息处理流程化、事物流程化。
	* 责任链模式实现步骤
		1.提供处理类的抽象父类:抽象客户端如何将请求数据传递给方法
		2.依次创建具体处理者子类并实现其处理方法
			·是否自行处理这个请求
			·是否将该请求沿着链进行传递
		3.客户端处理链(组装链+触发处理者)，客户端需要准备好处理以下情况:
			·链中可能只有单个链接
			·部分请求可能无法到达链尾
			·其他请求可能直到链尾都未被处理
*/
//请假
//抽象一个处理者类
class Handler
{
public:
	Handler() :pnext(nullptr) {}
	//转移下一位
	void SetNextHandler(Handler* pnext)  //设置下一个处理者
	{
		this->pnext = pnext;
	}
	//具体请求
	virtual void HandlerRequest(int days) = 0; //处理请求
protected:
	Handler* pnext; //下一个处理者
};

class Director :public Handler
{
public:
	void HandlerRequest(int days)
	{
		cout << "主管：";
		if (days <= 1)
		{
			cout << "同意请假" << endl;
		}
		else
		{
			cout << "请假太长，找经理" << endl;
			pnext->HandlerRequest(days);
		}
	}
};

class Manager :public Handler
{
public:
	void HandlerRequest(int days)
	{
		cout << "经理：";
		if (days <= 3)
		{
			cout << "同意请假" << endl;
		}
		else
		{
			cout << "请假太长，找老板" << endl;
			pnext->HandlerRequest(days);
		}
	}
};

class Boss :public Handler
{
public:
	void HandlerRequest(int days)
	{
		cout << "老板：";
		if (days <= 7)
		{
			cout << "同意请假" << endl;
		}
		else
		{
			cout << "请假太长，但没有薪水，不批准" << endl;
		}
	}
};

//int main()
//{
//	//组装链
//	Handler* director = new Director;
//	Handler* manager = new Manager;
//	Handler* boss = new Boss;
//
//	director->SetNextHandler(manager);
//	manager->SetNextHandler(boss);
//	boss->SetNextHandler(nullptr);
//
//	cout << "请假一天" << endl;
//	director->HandlerRequest(1);
//	cout << "请假三天" << endl;
//	director->HandlerRequest(3);
//	cout << "请假七天" << endl;
//	director->HandlerRequest(7);
//	cout << "请假十天" << endl;
//	director->HandlerRequest(10);
//	return 0;
//}