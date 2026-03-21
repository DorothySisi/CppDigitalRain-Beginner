#include <iostream>
#include <vector>
#include <string>
using namespace std;

/*
 * 建造者模式
	* 什么是建造者模式
		建造者模式是一种对象创建型模式之一，用来隐藏复合对象的创建过程，
		它把复合对象的创建过程加以抽象，通过子类继承和重载的方式，
		动态地创建具有复合属性的对象。官方说法就是将一个复杂对象的构造与它的表示分离，
		使同样的构建过程可以创建不同的表示。
	* 为什么使用建造者模式
		主要解决在软件系统中，有时候面临着"一个复杂对象"的创建工作，
		其通常由各个部分的子对象用一定的算法构成;由于需求的变化，
		这个复杂对象的各个部分经常面临着剧烈的变化，但是将它们组合在一起的算法却相对稳定。
	* 建造者模式实现步骤
		1.提供抽象建造者类: 为创建产品各个部分，统一抽象接口
		2.提供具体建造者类:具体实现抽象建造者各个部件的接口
		3.提供多个具体产品类:具体的创建产品的各个部分
		4.提供一个指挥类:负责安排和调度复杂对象的各个建造过程
*/

//电脑组装：显示器，鼠标，键盘，主机
//1.找到老板告诉需求
//2.客服安排技术人员组装
//3.产品组装完成

//抽象产品类
class AbstractProduct
{
public:
	virtual void SetDisplayer(string displayer) = 0;
	virtual void SetMouse(string mouse)		    = 0;
	virtual void SetKeyboard(string keyboard)   = 0;
	virtual void SetHost(string host)			= 0;
	virtual void Show()							= 0;
};

//具体产品类
class Computer : public AbstractProduct
{
	void SetDisplayer(string displayer)
	{
		m_list.push_back(displayer);   //将显示器加入到列表中
	}

	void SetMouse(string mouse)
	{
		m_list.push_back(mouse);	  //将鼠标加入到列表中
	}

	void SetKeyboard(string keyboard)
	{
		m_list.push_back(keyboard);		//将键盘加入到列表中
	}

	void SetHost(string host)
	{
		m_list.push_back(host);			//将主机加入到列表中
	}

	void Show()
	{
		cout << "电脑配置清单：" << endl;
		for (auto item : m_list)  //遍历列表，输出各个部件
		{
			cout << item << endl;
		}
	}
	vector<string> m_list;  //存储各个部件
};

//抽象建造者类
class AbstractBuilder
{
public:
	AbstractBuilder() : m_product(new Computer()) {}
	//抽象构造
	virtual void BuildDisplayer(string displayer)	= 0;
	virtual void BuildMouse(string mouse)			= 0;
	virtual void BuildKeyboard(string keyboard)		= 0;
	virtual void BuildHost(string host)				= 0;
	AbstractProduct* GetProduct() { return m_product; }
protected:
	AbstractProduct* m_product;  //指向具体产品类
};

//具体建造者类
class ConcreteBuilder : public AbstractBuilder
{
	void BuildDisplayer(string displayer)
	{
		m_product->SetDisplayer(displayer);
	}
	void BuildMouse(string mouse)
	{
		m_product->SetMouse(mouse);
	}
	void BuildKeyboard(string keyboard)
	{
		m_product->SetKeyboard(keyboard);
	}
	void BuildHost(string host)
	{
		m_product->SetHost(host);
	}
	void Show()
	{
		m_product->Show();
	}
};

//指挥者类
class Director
{
public:
	Director(AbstractBuilder* pBuilder):m_builder(pBuilder) {}
	AbstractProduct* createProduct(string displayer, string mouse, string keyboard, string host)
	{
		m_builder->BuildDisplayer(displayer);
		m_builder->BuildMouse(mouse);
		m_builder->BuildKeyboard(keyboard);
		m_builder->BuildHost(host);
		return m_builder->GetProduct();
	}
private:
	AbstractBuilder* m_builder;  //指向具体建造者类
};
 
//int main()
//{
//	AbstractBuilder* pBuilder = new ConcreteBuilder(); //创建具体建造者类对象
//	Director director(pBuilder); //创建指挥者类对象
//	AbstractProduct* pProduct = director.createProduct("索尼显示器", "罗技鼠标", "潜行者键盘", "联想拯救者"); //调用指挥者类方法，创建产品
//	pProduct->Show(); //输出产品信息
//	delete pBuilder; //销毁建造者类对象
//	delete pProduct; //销毁产品对象
//	return 0;
//}