#include <iostream>
#include <string>
using namespace std;

/*
 * 适配器模式
	* 什么是适配器模式
		适配器模式是将一个类的接口转换成客户希望的另外一个接口。
		适配器模式使得原本由于接口不兼容而不能一起工作的那些类可以一起工作。
		好比日本现在就只提供110V的电压，而我的电脑就需要220V的电压，那怎么办啦?
		适配器就是干这活的，在不兼容的东西之间搭建一座桥梁，让二者能很好的兼容在一起工作。
	* 为什么使用适配器模式
		在软件开发中，有的时候系统的数据和行为都正确，
		但接口不符合，我们应该考虑使用适配器模式，
		目的是使控制范围之外的一个原有对象与某个接口匹配。
		举个例子:在开发一个模块的时候，有一个功能点实现起来比较费劲，
		但是，之前有一个项目的模块实现了一样的功能点:但是现在这个模块的接口和之前的那个模块的接口是不一致的。
		此时，作为项目经理的你，该怎么办啦?
		使用适配器模式，将之前实现的功能点适配进新的项目了。
	* 适配器模式实现步骤
		1.适配器实现与其中一个现有对象兼容的接口
		2.现有对象可以使用该接口安全地调用适配器方法
		3.适配器方法被调用后将以另一个对象兼容的格式和顺序将请求传递给该对象
	* 一般适配器模式分为以下两类:
		对象适配器	:适配器实现了其中一个对象的接口， 并对另一个对象进行封装
		类适配器	:适配器同时继承两个对象的接口
*/

//对象适配器
//电源插座 ，三插头和二插头电源适配器
class ThreeOutlet
{
public:
	void ThreeOutletCharge()
	{
		cout << "三插头电源充电中..." << endl;
	}
};

class AbstractTwoOutlet
{
	public:
		virtual void TwoOutletCharge() = 0;
};

class TowOutlet : public AbstractTwoOutlet
{
public:
	void TwoOutletCharge()
	{
		cout << "二插头电源充电中..." << endl;
	}
};
//对于对象做适配
class OutletAdapterObject : public AbstractTwoOutlet
{
public:
	OutletAdapterObject(ThreeOutlet* pOut)  //构造函数，传入三插头电源对象
	{
		this->pOut = pOut;
	}

	void TwoOutletCharge()  //实现适配器的接口
	{
		Convertor();
		pOut->ThreeOutletCharge();  //调用三插头电源的接口
	}

	void Convertor()  //转换器，将三插头转为二插头
	{
		cout << "三插头转二插头:" << endl;  //转换过程

	}

protected:
	ThreeOutlet* pOut;
};

//类适配器
class OutletAdapterClass : public AbstractTwoOutlet, public ThreeOutlet
{
public:
	void TwoOutletCharge()
	{
		Convertor();
		ThreeOutletCharge();
	}
	void Convertor()
	{
		cout << "三插头转二插头:" << endl;
	}
};
//int main()
//{
//	//ThreeOutlet* pThree = new ThreeOutlet;
//	//pThree->ThreeOutletCharge();
//	//AbstractTwoOutlet* pTwo = new OutletAdapterObject(pThree);
//	//pTwo->TwoOutletCharge();
//	//delete pTwo;
//	//delete pThree;
//
//	ThreeOutlet* pThree = new ThreeOutlet;
//	pThree->ThreeOutletCharge();
//	AbstractTwoOutlet* pTwo = new OutletAdapterClass;
//	pTwo->TwoOutletCharge();
//	delete pTwo;
//	delete pThree;
//	return 0;
//}