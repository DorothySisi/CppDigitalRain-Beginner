#include <iostream>
#include <string>
#include <list>
using namespace std;

/*
 * 访问者模式
	* 什么是访问者模式
		访问者模式是行为模式之一，它分离对象的数据和行为，使用访问者模式模式，
		可以不修改已有类的情况下，增加新的操作角色和职责
	* 为什么使用访问者模式
		访问者模式通过在访问者对象中为多个目标类提供相同操作的变体，让你能在属于不同类的一组对象上执行同一操作;
		访问者模式将所有非主要的行为抽取到一组访问者类中， 使得程序的主要类能更专注于主要的工作;
		当某个行为仅在类层次结构中的一些类中有意义，而在其他类中没有意义时，你可将该行为抽取到单独的访问者类中，
		只需实现接收相关类的对象作为参数的访问者方法并将其他方法留空即可。
	* 访问者模式实现步骤
		1.提供一个抽象访问者类:声明了一个或者多个访问操作，形成所有的具体元素角色必须实现的抽象方法
		2.提供一个具体访问者类:实现抽象访问者角色所声明的抽象方法，也就是抽象访问者所声明的各个访问操作
		3.提供一个抽象被访问者类:声明一个接受操作，接受一个访问者对象作为一个变量的抽象方法
		4.提供一个或多个被访问者类:被访问者的抽象方法的具体实现
		5.提供一个结构对象类:可以遍历结构中的所有元素:如果有需要，可提供访问元素接口，元素可设计存储到容器中
*/

//约会
class ParkElement;
class Visitor
{
public:
	virtual void Visit(ParkElement* park) = 0;
protected:
	string name;
};

class ParkElement
{
public:
	virtual void Accept(Visitor* visitor) = 0;
	string GetAddr() { return addr; }
protected:
	string addr;
};

//访问对象
//小树林
class Grove :public ParkElement
{
	public:
		Grove() { this->addr = "小树林"; }
		void Accept(Visitor* visitor)
		{
			visitor->Visit(this);
		}
};
//情趣酒店
class Lake :public ParkElement
{
public:
	Lake() { this->addr = "湖"; }
	void Accept(Visitor* visitor)
	{
		visitor->Visit(this);
	}
};

//访问者类
class Moying :public Visitor
{
public:
	Moying(){this->name = "末影";}
	void Visit(ParkElement* park)
	{
		cout << name << "在" << park->GetAddr() << "约会" << endl;
	}
};
class MM :public Visitor
{
public:
	MM() { this->name = "美女"; }
	void Visit(ParkElement* park)
	{
		cout << name << "在" << park->GetAddr() << "约会" << endl;
	}
};
class Lovers : public Visitor
{
public:
	Lovers(){this->name = "情侣";}
	void Visit(ParkElement* park)
	{
		cout << name << "在" << park->GetAddr() << "野战" << endl;
	}
};

//结构对象类
class Park :public ParkElement
{
public:
	Park() {}
	void SetPark(ParkElement* parkElement)
	{
		parkList.push_back(parkElement);
	}
	void Accept(Visitor* visitor)
	{
		for (auto v : parkList)
		{
			v->Accept(visitor);
		}
	}
private:
	list<ParkElement*>parkList;
};
//int main()
//{
//	cout << "直接访问：" << endl;
//	//访问者
//	Moying* pMy = new Moying;
//	MM* pMM = new MM;
//	Lovers* pLovers = new Lovers;
//
//	//访问对象
//	Grove* pGrove = new Grove;
//	Lake* pLake = new Lake;
//
//	pLake->Accept(pMy);
//	pGrove->Accept(pMy);
//
//	pLake->Accept(pMM);
//	pGrove->Accept(pMM);
//
//	pLake->Accept(pLovers);
//	pGrove->Accept(pLovers);
//
//	cout << endl;
//	//结构对象
//	cout << "通过结构对象访问：" << endl;
//	Park* p = new Park;
//	p->SetPark(pLake);
//	p->SetPark(pGrove);
//	p->Accept(pMy);
//	p->Accept(pMM);
//	p->Accept(pLovers);
//
//	return 0;
//}