#include <iostream>
#include <string>
#include <list>
using namespace std;

/*
 * 组合模式
	* 什么是组合模式
		组合模式是一种结构型设计模式，你可以使用它将对象组合成树状结构，
		并且能像使用独立对象一样使用它们。
	* 为什么使用组合模式
		组合模式为你提供了两种共享公共接口的基本元素类型: 简单叶节点和复杂容器。
		容器中可以包含叶节点和其他容器。 
		这使得你可以构建树状嵌套递归对象结构。
		如果你希望客户端代码以相同方式处理简单和复杂元素，可以使用该模式。
		组合模式中定义的所有元素共用同-个接口。
		在这一接口的帮助下，客户端不必在意其所使用的对象的具体类。
	* 组合模式实现步骤
		1.提供一个组件类		:描述复杂元素的通用接口和方法
		2.创建一个叶子节点类	:描述简单元素
		3.提供一个容器类		:表示复杂元素
		4.容器类中定义添加和删除子元素的方法
*/
//文件组织

class Root  //公用接口
{
public:
	virtual void Display()			= 0;  // 显示根节点
	virtual void Add(Root* file)	= 0;  // 添加子节点
	virtual void Remove(Root* file) = 0;  // 删除子节点
	virtual list<Root*> GetChild()	= 0;  // 获取子节点列表
};

class File : public Root  //叶子节点
{
public:
	File(string name):name(name) {}
	void Display()// 显示根节点
	{
		cout << name << endl;
	}

	void Add(Root* file) // 添加子节点
	{
		//m_list.push_back(file);
	}

	void Remove(Root* file) // 删除子节点
	{}

	list<Root*> GetChild()// 获取子节点列表
	{
		return m_list;
	}
protected:
	string name;
	list<Root*> m_list;
};

class Floder : public Root  //容器
{
	public:
		void Display() 
		{
			cout << name << endl;
		}
		void Add(Root* file)
		{
			m_list.push_back(file);
		}
		void Remove(Root* file)
		{
			m_list.remove(file);
		}
		list<Root*> GetChild() 
		{
			return m_list;
		}
	private:
		string name;
		list<Root*> m_list;
};

//统一访问接口
void ShowTree(Root* file, int level)
{
	list<Root*> root;
	int i = 0;
	for (int i = 0; i < level; i++)
	{
		cout << "--";

	}
	file->Display();
	root = file->GetChild();
	if (!root.empty())
	{
		for (auto v : root)
		{
			if (v->GetChild().empty())
			{
				for (int i = 0; i < level + 1; i++)
				{
					cout << "--";
				}
				v->Display();
			}
			else
			{
				ShowTree(v, level + 1);
			}
		}
	}
}

//int main()
//{
//	Floder* root = new Floder("C:");
//	Floder* d1 = new Floder("dir1");
//	File* f1 = new File("file1.txt");
//
//	Floder* d2 = new Floder("dir2");
//	File* f2 = new File("file2.txt");
//
//	root->Add(d1);
//	root->Add(d2);
//
//	d1->Add(f1);
//	d2->Add(f2);
//
//	ShowTree(root, 0);
//	return 0;
//}