#include <iostream>
#include <string>
#include <vector>
using namespace std;

/*
 * 观察者模式
	* 什么是观察者模式
		观察者模式是行为模式之一，它的作用是当一个对象的状态发生变化时，
		能够自动通知其 他关联对象，自动刷新对象状态
	* 为什么使用观察者模式
		当一个对象状态的改变需要改变其他对象，或实际对象是事先未知的或动态变化的时，
		观察者模式适合描述此类问题。
		当应用中的一些对象必须观察其他对象时，
		可使用该模式，但仅能在有限时间内或特定情况下使用。
	* 观察者模式实现步骤
		1.提供一个抽象目标类	:被观察的对象，抽象基本的属性状态及其他操作
		2.提供一个具体目标类	:被观察的对象对象具体实现
		3.提供一个抽象观察者类	:抽象观察者的具体的业务逻辑处理
		4.提供一个具体观察者类	:观察者的具体实现，得到通知后将完成一些具体的业务逻辑处理
*/

//上班摸鱼
class Boss;
class Staff
{
public:
	Staff(string name, Boss* boss) :name(name), boss(boss) {}
	void Updata(string action)
	{
		cout << name << "收到信息:" << action << endl;
		if (action == "老板走进来")
		{
			cout << "认真工作" << endl;
		}
		if (action == " 老板走出去")
		{
			cout << "摸鱼" << endl;
		}
	}
private:
	string name;
	Boss* boss;
};
class Boss
{
public:
	void AddStaff(Staff* pstaff)
	{
		staff.push_back(pstaff);
	}

	void Notify(string action)
	{
		for (auto v : staff)
		{
			v->Updata(action);
		}
	}

	void SetAction(string action)
	{
		this->action = action;
		Notify(action);
	}
private:
	string action;
	vector<Staff*>staff;
};



//int main()
//{
//	//创建观察者
//	Boss* pBoss = new Boss;
//
//	//创建被观察者
//	Staff* pStaff1 = new Staff("小明", pBoss);
//	Staff* pStaff2 = new Staff("小红", pBoss);
//
//	//建立关联
//	pBoss->AddStaff(pStaff1);
//	pBoss->AddStaff(pStaff2);
//
//	//观察状态
//	pBoss->SetAction("老板走进来");
//	pBoss->SetAction(" 老板走出去");
//	delete pBoss;
//	delete pStaff1;
//	delete pStaff2;
//
//	return 0;
//}