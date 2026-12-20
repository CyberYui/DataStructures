/*求一个带权有向图的关键路径*/
/*
0 1 14
1 5 22
1 2 25
2 3 17
2 6 34
3 4 24
4 7 13
5 6 35
6 4 12
-1 -1 -1
//图的具体内容查看本目录的Graph_8.png
*/

/*
2026-12-20 修改:
1. 图只需要输入一次,逆邻接表由 BuildInverseGraph 从邻接表自动派生,
   避免原来 ReadGraph / ReadInverseGraph 各输一遍导致两边数据不一致;
2. 去掉了未使用的 result 变量;
3. 输出里加上 ve / vl 数组和每个关键活动的权值,方便对照 Graph_8.png 检查。
*/

#include <stdio.h>
#include <stdlib.h>
#include "graphlistutil.h"
#include "graphinverselistutil.h"
#include "LinkedStack.h"
#include "criticalpath.h"

#define VERTEX_NUM 8

int main()
{
	GraphList *graphList = InitGraph(VERTEX_NUM);
	ReadGraph(graphList);

	GraphInverseList *graphInverseList = InitInverseGraph(VERTEX_NUM);
	BuildInverseGraph(graphInverseList, graphList);

	WriteGraph(graphList);
	WriteInverseGraph(graphInverseList);

	criticalPath(graphList, graphInverseList);

	return 0;
}
