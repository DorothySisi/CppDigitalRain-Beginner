#include <iostream>
#include <vector>
#include <string>
using namespace std;

/*
 * 迭代器模式
	* 什么是迭代器模式
		迭代器模式是一种行为设计模式，让你能在不暴露集合底层表现形式(C++STL中的迭代器)的情况下遍历集合中所有的元素
	* 为什么使用迭代器模式
		迭代器封装了与复杂数据结构进行交互的细节，为客户端提供多个访问集合元素的简单方法。
		这种方式不仅对客户端来说非常方便，而且能避免客户端在直接与集合交互时执行错误或有害的操作，从而起到保护集合的作用。
		重要迭代算法的代码往往体积非常庞大。
		当这些代码被放置在程序业务逻辑中时，它会让原始代码的职责模糊不清，降低其可维护性。
		因此将遍历代码移到特定的迭代器中可使程序代码更加精炼和简洁。
	* 迭代器模式实现步骤
		1.提供一个迭代器类抽象类:抽象实现迭代功能的最小定义方法集
		2.提供一个迭代器类		:定义实现迭代功能的最小定义方法集
		3.提供一个容器抽象类	:抽象基本功能以及提供类似迭代器类的方法
		4.提供一个容器具体类	:定义基本功能以及提供类似迭代器类的方法
*/


// 迭代器类模板：用于遍历Container容器
// T：容器中存储的元素类型；U：容器的类型（即Container<T>）
template<class T,class U>
class Iterator
{
public:
	// 定义迭代器类型：复用vector的迭代器
	typedef typename vector<T>::iterator iter_type;

	// 构造函数：初始化容器指针和迭代器
    // data：指向容器对象的指针；reverse：是否反向遍历（当前代码未实现反向逻辑）
	Iterator(U* data, bool reverse = false) :m_data(data), iter(data->m_data.begin()) {}

	// 重置迭代器到容器的起始位置
	void Begin()
	{
		iter = m_data->m_data.begin();
	}

	// 迭代器向后移动一位
	void Next()
	{
		iter++;
	}

	// 判断迭代器是否到达容器的末尾
	bool End()
	{
		return(iter == m_data->m_data.end());
	}

	// 获取当前迭代器指向的元素的迭代器
	iter_type Current()
	{
		return iter;
	}
protected:
	U* m_data;       // 指向容器对象的指针
	iter_type iter;  // 容器内部vector的迭代器
};

// 容器类模板：存储元素并提供创建迭代器的接口
template<class T>
class Container
{
	// 声明Iterator为友元类，使得Iterator可以访问Container的保护成员m_data
	friend class Iterator<T, Container>;

public:
	// 向容器中添加元素
	void Add(T data)
	{
		m_data.push_back(data);
	}

	// 创建并返回一个迭代器对象（动态分配内存，需要手动释放）
	Iterator<T, Container>* CreateIterator()
	{
		return new Iterator<T, Container>(this);
	}

protected:
	vector<T>m_data;  // 存储元素的底层容器（vector）
};

// 自定义数据类：包含一个整型成员变量
class Data
{
public:
	// 构造函数：初始化m_data，默认值为0
	Data(int data = 0):m_data(data){}

	// 设置数据
	void SetData(int data)
	{
		m_data = data;
	}

	// 获取数据
	int GetData()
	{
		return m_data;
	}
private:
	int m_data;   // 储存的整型数据
};

//int main()
//{
//	Container<int> intData;
//	for (int i = 0; i < 10; i++)
//	{
//		intData.Add(i);
//	}
//	Iterator<int, Container<int>>* iter1 = intData.CreateIterator();
//	for (iter1->Begin(); !iter1->End(); iter1->Next())
//	{
//		cout << *iter1->Current() << " " ;
//	}
//	cout << endl;
//
//	Container<Data> testData;
//	testData.Add(Data(100));
//	testData.Add(Data(200));
//	testData.Add(Data(300));
//	Iterator<Data, Container<Data>>* iter2 = testData.CreateIterator();
//	for (iter2->Begin(); !iter2->End(); iter2->Next())
//	{
//		cout << iter2->Current()->GetData() << endl;
//	}
//	cout << endl;
//
//	// 释放迭代器内存
//	delete iter1;
//	delete iter2;
//
//	return 0;
//}