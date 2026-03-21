#include <iostream>
using namespace std;

/*
* 单例模式优缺点
优点
    在内存中只有一个对象，节省内存空间:
    避免频繁的创建销毁对象，可以提高性能
    避免对共享资源的多重占用，简化访问，
    为整个系统提供一个全局访问点。
缺点:
    不适用于变化频繁的对象;
    如果实例化的对象长时间用，系统会认为该对象是垃圾而被回收，这可能会导致对象状态的丢失;
*/

//懒汉式
class SingleTon01
{
public:
    static SingleTon01* m_singleTon;  // 静态指针

    static SingleTon01* GetInstance()  // 提供静态方法
    {
        if(m_singleTon == NULL)
        {
            m_singleTon = new SingleTon01;
        }
        return m_singleTon;
    }

    void TestPrint()
    {
        cout<<"测试调用"<<endl;
    }

private:
    SingleTon01()  // 构造函数私有化
    {
       //cout << "构造对象" << endl;
        m_singleTon = NULL;
    }
};

//饿汉式
class SingleTon02
{
public:
    static SingleTon02* m_singleTon;  // 静态指针

    static SingleTon02* GetInstance()  // 提供静态方法
    {
       /* if (m_singleTon == NULL) // 饿汉式：不允许多次实例化
        {
            m_singleTon = new SingleTon;
        }*/
        return m_singleTon;
    }

    void TestPrint()
    {
        cout << "测试调用" << endl;
    }

private:
    SingleTon02()  // 构造函数私有化
    {
        //cout << "构造对象" << endl;
        m_singleTon = NULL;
    }
};

//懒汉式
SingleTon01* SingleTon01::m_singleTon = NULL;  // 静态指针初始化

//饿汉式
SingleTon02* SingleTon02::m_singleTon = new SingleTon02;  // 静态指针初始化

//int main()
//{
//    SingleTon01* p1 = SingleTon01::GetInstance();
//    SingleTon01* p2 = SingleTon01::GetInstance();
//    cout<<"p1:"<<hex<<p1<<endl;
//    cout<<"p2:"<<hex<<p2<<endl;
//    p1->TestPrint();
//    p2->TestPrint();
//    return 0;
//}