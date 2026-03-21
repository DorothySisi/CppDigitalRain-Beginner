#include <iostream>
#include <string>
#include <vector>
using namespace std;

/*
 * 备忘录模式
	* 什么是备忘录模式
		备忘录模式是一种行为设计模式，允许在不暴露对象实现细节的情况下保存和恢复对象之前的状态。
		(浏览器回退、编辑器撤销与重做、虚拟机生成快照与恢复、游戏悔棋等)
	* 为什么使用备忘录模式
		备忘录模式允许你复制对象中的全部状态(包括私有成员变量)，并将其独立于对象进行保存。 
		尽管大部分人因为“撤销”这个用例才记得该模式，但其实它在处理事务(比如需要在出现错误时回滚一个操作) 
		的过程中也必不可少,备忘录让对象自行负责创建其状态的快照。
		任何其他对象都不能读取快照，这有效地保障了数据的安全性
	* 备忘录模式实现步骤
		1.提供一个原发器类:真正要被保存或恢复的对象，其负责创建一个备忘录，可以存储、恢复需要状态信息
		2.提供一个备忘录类:用于存储原生器对象的的内部状态，防止外部直接访问原生器对象
		3.提供一个管理者类:负责存储备忘录，但不能对备忘录内容进行操作和访问，只能将备忘录传递给其他对象
*/
//下棋回退
class Memento
{
public:
	Memento(string name, pair<int, int> pos) :name(name), pos(pos) {}
	string GetName()
	{
		return name;
	}
	pair<int, int> GetPos()
	{
		return pos;
	}
	void Show()
	{
		cout << name << ":(" << pos.first << "," << pos.second << ")" << endl;
	}
private:
	string name;
	pair<int, int>pos;
};

class Chess
{
public:
	Chess(string name, pair<int, int> pos):name(name), pos(pos) {}

	//走一下
	void SetChess(string name, pair<int, int>pos)
	{
		this->name = name;
		this->pos  = pos;
	}

	//保存
	Memento* saveState()
	{
		return new Memento(name, pos);
	}

	//回退
	void Restore(Memento* memento)
	{
		name = memento->GetName();
		pos  = memento->GetPos();
	}

protected:
	string name;
	pair<int, int>pos;
};

//管理类
class Careaker
{
public:
	void AddMemento(Memento* memento)
	{
		if (step < Mem.size())
		{
			Mem[step] = memento;
		}
		else
		{
			Mem.push_back(memento);
		}
		Mem.push_back(memento);
		step++;
	}
	Memento* GetMemento(int index)
	{
		//步数满足条件
		step = index;
		return Mem[step];
	}
	void Show()
	{
		for (int i = 0; i < step ;i++)
		{
			cout << "step:" << i + 1 << "手" << endl;
			Mem[i]->Show();
		}
	}
protected:
	vector<Memento*>Mem;
	static int step;
};

int Careaker::step = 0;

//int main()
//{
//	Chess* pc = new Chess("车", { 4,3 });
//	Careaker* pcaretaker = new Careaker;
//	pcaretaker->AddMemento(pc->saveState());
//	pcaretaker->Show();
//
//	cout << endl;
//
//	pc->SetChess("马", { 3,3 });
//	pcaretaker->AddMemento(pc->saveState());
//	pcaretaker->Show();
//
//	cout << endl;
//
//	pc->SetChess("炮", { 6,6 });
//	pcaretaker->AddMemento(pc->saveState());
//	pcaretaker->Show();
//
//	cout << endl;
//
//	pc->Restore(pcaretaker->GetMemento(1));
//	pcaretaker->Show();
//
//
//	return 0;
//}