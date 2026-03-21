#include <iostream>
#include <string>
#include <sstream>
#include <map>
#include <initializer_list>
using namespace std;

/*
 * 享元模式
	* 什么是享元模式
		享元模式是一种结构型设计模式，它摒弃了在每个对象中保存所有数据的方式，
		通过共享多个对象所共有的相同状态，让你能在有限的内存容量中载入更多对象。
	* 为什么使用享元模式
		通过复用相同的对象来减少对象的创建数量，创建更小的对象组，并通过共享实现重用。
		通过归类，将对象的属性分为内蕴状态和外蕴状态。
		外蕴状态是对象的外部描述，是每个对象的可变部分，
		比如对工具的使用地点、使用时间、使用人、工作内容的描述，
		这些属性不属于对象本身，而是根据每回使用情况进行变化的，
		这就需要制作成接口进行外部调用，
		而外蕴状态的维护是由调用者维护的，对象内不进行维护。
	* 享元模式实现步骤
		1.提供一个抽象享元角色类		:具体享元类的父类，规定一些需要实现的公共接口
		2.提供一个或者多个具体享元角色	:实现了抽象享元角色规定的方法
		3.提供一个享元工厂角色类		:负责创建和管理享元角色
*/

//事物属性的抽象，分为两部分
//车库
//class SharedState
//{
//public:
//	SharedState(const string brand,const string model,const string color):
//		brand(brand),model(model),color(color){}
//
//	const string GetBrand()const{return brand;}
//	const string GetModel()const{return model;}
//	const string GetColor()const{return color;}
//
//	friend ostream& operator<<(ostream& out, const SharedState& ss)
//	{
//		return out << "[" << ss.brand << "," << ss.model << "," << ss.color << "]";
//	}
//
//private:
//	string brand;  //品牌
//	string model;  //型号
//	string color;  //颜色
//};
//
//class UniqueState
//{
//public:
//	UniqueState(const string owner,const string plates):owner(owner),plates(plates){}
//	const string GetOwner() const{return owner; }
//	const string GetPlates()const{return plates;}
//	friend ostream& operator<<(ostream& out, const UniqueState& us)   //友元函数
//	{
//		return out << "[" << us.owner << "," << us.plates << "]";
//	}
//private:
//	string owner;  //拥有者
//	string plates; //车牌号
//};
//
//class Flyweight
//{
//	public:
//		Flyweight(const SharedState* shared_state):share_state(new SharedState(*shared_state))  //拷贝构造函数
//		{
//
//		}
//		Flyweight(const Flyweight& other) :share_state(new SharedState(*other.share_state))  //拷贝构造函数
//		{
//
//		}
//		SharedState* GetSharedState() const{ return share_state; }  //获取共享状态
//		void Show(const UniqueState& unique_state)  //显示
//		{
//			cout << "共享数据：" << *share_state << endl;
//			cout << "独特数据：" << unique_state << endl;
//		}
//	private:
//		SharedState* share_state;
//};

////享元工厂
//class FlyweightFactory
//{
//public:
//	FlyweightFactory(initializer_list<SharedState> shared_states)   //构造函数
//	{
//		for (auto v : shared_states)
//		{
//			this -> flyweight.insert(make_pair<string, Flyweight>(this->GetKey(v), Flyweight(&v)));  //创建享元对象
//			//this -> flyweight.insert(make_pair<string, Flyweight>(this->GetKey(v),Flyweight(&v)));  //创建享元对象
//		}
//	}
//	Flyweight GetFlyweigth(const SharedState& shared_state)
//	{
//		string Key = this->GetKey(shared_state);
//		if (this->flyweight.find(Key) == this->flyweight.end())
//		{
//			cout << "车库未找到这个款式......" << endl;
//			this->flyweight.insert(make_pair(Key, Flyweight(&shared_state)));
//			cout << "第一次入库成功" << endl;
//		}
//		else
//		{
//			cout << "车库已有这个款式......" << endl;
//		}
//		return this->flyweight.at(Key);
//	}
//
//	void ListFlyweights() const  //列出所有享元对象
//	{
//		int count = this ->flyweight.size();
//		cout << "车库总信息" << endl;
//		for (auto pair : this->flyweight)
//		{
//			cout << pair.first << "\n";
//		}
//	}
//private:
//	map<string, Flyweight*> flyweight;  //享元池
//	string GetKey(const SharedState& ss)const
//	{
//		return ss.GetBrand() + '-' + ss.GetModel() + '-' + ss.GetColor();
//	}
//};

//void AddCar
//(FlyweightFactory& ff, const string& plates, const string& owner, const string& brand, const string& model, const string& color)
//{
//	cout << "车型匹配成果：" << endl;
//	auto flyweight = ff.GetFlyweigth({ brand, model, color });
//	flyweight.Show({ owner, plates });
//}
//int main()
//{
//	FlyweightFactory* f = new FlyweightFactory(
//		{ 
//			{"奔驰","C63","红色"},
//			{"宝马","X5 ","蓝色"},
//			{"奥迪","A8 ","白色"} 
//		});
//	AddCar(*f, "京A88888", "张三", "奥迪", "A8", "白色");
//	AddCar(*f, "京A88888", "李四", "宝马", "X5", "蓝色");
//	AddCar(*f, "京A88888", "王五", "奔驰", "C63", "红色");
//	f->ListFlyweights();
//	delete f;
//	return 0;
//}