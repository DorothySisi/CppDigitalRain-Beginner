#include <iostream>
#include <string>
using namespace std;

/*

*/
void sub(int x[], int y[])  //数组减法
{
	for (int i = 1; i <= x[0]; i++)
	{
		if (x[i] < y[i])
		{
			x[i] = x[i] + 10;
			x[i + 1] = x[i + 1] - 1;
		}
		x[i] = x[i] - y[i];
	}
}
bool comp(int x[], int y[])
{
	if (x[0] > y[0])return true;
	if (x[0] < y[0])return false;
	if (x[0] == y[0])
	{
		for (int i = 1; i <= x[0]; i++)
		{
			if (x[i] > y[i])return true;
			if (x[i] < y[i])return false;
		}
	}
	return true;
}

void cpy(int x[], int y[], int offset)  //数组拷贝
{
	for (int i = 1; i <= x[0]; i++)
	{
		y[i + offset] = x[i];
	}
	y[0] = x[0] + offset;
}

//int main()
//{
	////高精度加法
	//string s1, s2;
	//int a1[210], a2[210], a3[210] = { 0 };
	//getline(cin, s1);  //输入第一个字符串
	//getline(cin, s2);  //输入第二个字符串
	//for (int i = 0; i < s1.size(); i++)  //字符串转数组
	//{
	//	a1[s1.size()-i-1]=s1[i]-'0';  //注意数组下标从0开始
	//}

	//for (int i = 0; i < s2.size(); i++)  //字符串转数组
	//{
	//	a2[s2.size()-i-1]=s2[i]-'0';  //注意数组下标从0开始
	//}

	//int len = s1.size();  //最长的字符串的长度
	//if (s2.size() > s1.size())  //最长的字符串的长度
	//{
	//	len = s2.size();  
	//}

	//for (int i = 0; i < len; i++)  
	//{
	//	a3[i] = a1[i] + a2[i];  //高精度加法
	//}
	//for (int i = len; i >= 0; i++)  //数组转字符串
	//{
	//	if (a3[i] >= 10)  //进位
	//	{
	//		a3[i + 1] = a3[i] + a3[i] / 10;  //进位
	//		a3[i] %= 10;  //进位
	//	}
	//}
	//if (a3[len] != 0)
	//{
	//	len++;
	//}
	//for (int i = len - 1; i >= 0; i--)
	//{
	//	cout << a3[i];
	//}

	////高精度减法
	//string s1, s2;
	//getline(cin, s1);  //输入第一个字符串
	//getline(cin, s2);  //输入第二个字符串
	//int a1[210], a2[210], a3[210] = { 0 };
	//char flag = '+';
	//if (s1.size() < s2.size() || s1.size() == s2.size() && s1 < s2)
	//{
	//	swap(s1, s2);
	//	flag = '-';
	//}
	//for (int i = 0; i < s1.size(); i++)  //字符串转数组
	//{
	//	a1[i] = s1[s1.size() - i - 1] - '0';  //注意数组下标从0开始
	//}
	//for (int i = 0; i < s2.size(i - 1] - '0';  //注意数组下标从0开始
	//}); i++)  //字符串转数组
	//{
	//	a2[i] = s2[s2.size() - 

	//for (int i = 0; i < s1.size(); i++)  //高精度减法
	//{
	//	if (a1[i] < a2[i])
	//	{
	//		a1[i] = a1[i] + 10;
	//		a1[i + 1] = a1[i + 1] - 1;
	//	}
	//	a3[i] = a1[i] - a2[i];
	//}
	//if (flag == '-')
	//{
	//	cout << flag;
	//}
	//int index = 0;
	//for (int i = s1.size() - 1; i >= 0; i--)
	//{
	//	if (a3[i] != 0)
	//	{
	//		index = i;
	//		break;
	//	}
	//}
	//for (int i = index; i >= 0; i--)
	//{
	//	cout << a3[i];
	//}

	////高精度乘法
	//string s = "";
	//int a[250] = { 0 };
	//int b = 0;
	//cin >> s >> b;

	//for (int i = 0; i < s.size(); i++)
	//{
	//	a[i] = s[s.size() - 1 - i] - '0';
	//}

	//for (int i = 0; i < s.size(); i++)
	//{
	//	a[i] =a[i] * b;
	//}

	//for (int i = 0; i < s.size() + 4; i++)
	//{
	//	if (a[i] >= 10)
	//	{
	//		a[i + 1] = a[i + 1] + a[i] / 10;
	//		a[i]  = a[i] % 10;
	//	}
	//}

	//int index = 0;
	//for (int i = s.size() + 4 - 1; i >= 0; i--)
	//{
	//	if (a[i] != 0)
	//	{
	//		index = i;
	//		break;
	//	}
	//}

	//for (int i = index; i >= 0; i--)
	//{
	//	cout << a[i];
	//}
	////高精度高精度乘法
	//string s1 = "", s2 = "";
	//int a[250] = { 0 }, b[250] = { 0 }, c[500] = { 0 };
	//cin >> s1 >> s2;
	//for (int i = 0; i < s1.size(); i++)
	//{
	//	a[i] = s1[s1.size() - 1 - i] - '0';
	//}
	//for (int i = 0; i < s2.size(); i++)
	//{
	//	b[i] = s2[s2.size() - 1 - i] - '0';
	//}
	//for (int i = 0; i < s2.size(); i++)
	//{
	//	for (int j = 0; j < s1.size(); j++)
	//	{
	//		c[j + 0] = c[j + 0] + a[j] * b[i];
	//		c[j + 1] = c[j + 1] + a[j] * b[i];
	//		c[j + 2] = c[j + 2] + a[j] * b[i];
	//	}
	//}

	////高精度除法
    ////单精度 / 单精度
	//int a = 0, b = 0, n = 0;
	//cin >> a >> b >> n;
	//cout << a / b << ".";
	//int t = a % b;
	//for (int i = 0; i < n; i++)
	//{
	//	t = t * 10 ;
	//	cout << t / b;
	//	t = t % b;
	//}
 //   //高精度 / 单精度
	//string s = "";  //被除数
	//int a[250] = { 0 };  //被除数
	//int b = 0;  //除数
	//int c[250] = { 0 };   //商
	//cin >> s >> b;
	//for (int i = 0; i < s.size(); i++)
	//{
	//	a[i] = s[i] - '0';
	//}

	//int t = 0;  //余数
	//for (int i = 0; i < s.size(); i++)
	//{
	//	t = t * 10 + a[i];
	//	if (t >= b)
	//	{
	//		c[i] = t / b;
	//		t = t % b;
	//	}
	//	else
	//	{
	//		c[i] = 0;
	//	}
	//}
	//int index = 0;
	//for (int i = 0; i < s.size(); i++)
	//{
	//	if (c[i] != 0)
	//	{
	//		index = i;
	//		break;
	//	}
	//}
	//for (int i = index; i < s.size(); i++)
	//{
	//	cout << c[i];
	//}
	//cout << ".............." << t;
    //高精度 / 高精度
	//string s1 = "";   //被除数
	//string s2 = "";   //除数
	//int a[250] = { 0 };  //被除数
	//int b[250] = { 0 };  //除数
	//int c[250] = { 0 };  //商
	//cin >> s1 >> s2;  
	//a[0] = s1.size();
	//b[0] = s2.size();
	//for (int i = 1; i <= a[0]; i++)
	//{
	//	a[i] = s1[i-1]-'0';
	//}
	//for (int i = 1; i <= b[0]; i++)
	//{
	//	b[i] = s2[i-1]-'0';
	//}
	//c[0] = a[0] - b[0] + 1;
	//int t[500] = { 0 };  //余数
	//for (int i = 1; i < c[0]; i++)
	//{
	//	memset(t, 0, sizeof(t));   //初始化
	//	cpy(b, t, i - 1);
	//	a[0] = b[0];
	//	while (comp(a, t) == true)
	//	{
	//		sub(a, t);
	//		c[i]++;
	//	}
	//}
	//return 0;
//}