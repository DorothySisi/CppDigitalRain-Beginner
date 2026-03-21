#include <iostream>
using namespace std;

/*

*/

//int n = 0;
//bool mark[6][6];
//int path[25][3];
//
//int dx[5] = { 0, 0, 1, 0, -1 };
//int dy[5] = { 0, 1, 0, -1, 0 };
//
//void print_path(int k)
//{
//	int count = 0;  // ¼ÆÊıÆ÷
//	count++;
//	cout << count << " : ";
//	for (int i = 1; i < k; i++)
//	{
//		cout << path [i][1]<< "," << path[i][2] << "->";
//	}
//	cout << path[k][1] << "," << path[k][2] << endl;
//}
//
//void dfs(int x, int y, int k)
//{
//	path[k][1] = x;
//	path[k][2] = y;
//	if (x == n && y == n)
//	{
//		print_path(k);
//		return;
//	}
//	for (int i = 1; i < 4; i++)
//	{
//		int tx = x + dx[i];
//		int ty = y + dy[i];
//		if (mark[tx][ty] == false && tx >= 1 && tx <= n && ty >= 1 && ty <= n)
//		{
//			mark[tx][ty] = true;
//			dfs(tx, ty, k + 1);
//			mark[tx][ty] = false;
//			path[k + 1][1] = 0;
//			path[k + 1][2] = 0;
//		}
//	}
//}
//
//int main()
//{
//	cin >> n;
//	mark[1][1] = true;
//	dfs(1, 1, 1); //
//	return 0;
//}