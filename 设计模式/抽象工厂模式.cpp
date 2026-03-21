#include <iostream>
using namespace std;

/*
*抽象工厂模式
	*什么是抽象工厂模式
		抽象工厂模式是所有形态的工厂模式中最为抽象和最一般性的。
		抽象工厂模式可以向 客户端提供一个接口，
		使得客户端在不必指定产品的具体类型的情况下，
		能够创建多个产品族的产品对象。
	*为什么使用抽象工厂模式
		抽象工厂方法是针对与一个产品族，使得易于交换产品系列，
		只需改变具体的工厂就可以使用不同的产品配置。
		当一个族中的产品对象被设计成一起工作且一个应用只是用同一族的对象，
		例如设计系统生成不同风格的U界面，按钮，边框等UI元素在一起使用，
		并且只能同属于一种风格，这很容易使用抽象工厂实现。
	*抽象工厂模式实现步骤
		1.提供一个抽象工厂类:   声明一组创建一族产品的工厂方法
		2.提供一个具体工厂类:   实现了在抽象工厂创建产品的工厂方法
		3.提供一个抽象产品类:   抽象产品中声明了产品具有的业务方法
		4.提供一个具体产品类:   实现抽象产品接口中声明的业务方法
*/

// 抽象产品类
class Product
{
	public:
		virtual void show() = 0;
};

//抽象产品族1
class KeyBoard:public Product{};

//具体产品类
class LogiKeyBoard :public KeyBoard
{
	void show()
	{
		cout << "罗技键盘" << endl;
	}
};
class RazerKeyBoard :public KeyBoard
{
	void show()
	{
		cout << "雷蛇键盘" << endl;
	}
};

//抽象产品族2
class Mouse:public Product{};

//具体产品类
class LogiMouse :public Mouse
{
	void show()
	{
		cout << "罗技鼠标" << endl;
	}
};
class RazerMouse :public Mouse
{
	void show()
	{
		cout << "雷蛇鼠标" << endl;
	}
};

//抽象工厂类
class Factory
{
	public:
		virtual KeyBoard*  createKeyBoard() = 0;
		virtual Mouse*	   createMouse()	= 0;
};

//具体工厂类
class LogiFactory :public Factory   //Logi工厂
{
	KeyBoard* createKeyBoard()
	{
		return new LogiKeyBoard();
	}
	Mouse* createMouse()
	{
		return new LogiMouse();
	}
};

class RazerFactory :public Factory   //Razer工厂
{
	KeyBoard* createKeyBoard()
	{
		return new RazerKeyBoard();
	}
	Mouse* createMouse()
	{
		return new RazerMouse();
	}
};


//int main()
//{
//	Factory* factory = new LogiFactory();   //创建Logi工厂对象
//	KeyBoard* keyBoard = factory->createKeyBoard();   //创建键盘对象
//	Mouse* mouse = factory->createMouse();   //创建鼠标对象
//	keyBoard->show();   //显示键盘信息
//	mouse->show();   //显示鼠标信息
//
//	delete keyBoard;   //释放键盘对象
//	delete mouse;   //释放鼠标对象
//	delete factory;   //释放工厂对象
//
//	factory = new RazerFactory();   //创建Razer工厂对象
//	keyBoard = factory->createKeyBoard();   //创建键盘对象
//	mouse = factory->createMouse();   //创建鼠标对象
//	keyBoard->show();   //显示键盘信息
//	mouse->show();   //显示鼠标信息
//
//	delete keyBoard;   //释放键盘对象
//	delete mouse;   //释放鼠标对象
//	delete factory;   //释放工厂对象
//
//	keyBoard = nullptr;   //释放键盘对象
//	mouse = nullptr;      //释放鼠标对象
//	factory = nullptr;    //释放工厂对象
//	return 0;
//}