// 207. 课程表
// https://leetcode.cn/problems/course-schedule/

#include "../../../data_structures/Queue.h"
#include "../../../data_structures/Vector.h"

namespace ds = jgl::ds;

class Solution {
public:
    // DFS 三色标记。遇到处于当前递归路径的顶点即存在环。
    bool canFinish1(int numCourses, ds::Vector<ds::Vector<int>>& prerequisites) {
        ds::Vector<ds::Vector<int>> edges(numCourses);
        for (const auto& p : prerequisites) edges[p[1]].push_back(p[0]);
        ds::Vector<int> color(numCourses);
        const auto visit = [&](const auto& self, int course) -> bool {
            if (color[course] != 0) return color[course] == 2;
            color[course] = 1;
            for (int next : edges[course])
                if (!self(self, next)) return false;
            color[course] = 2;
            return true;
        };
        for (int course = 0; course < numCourses; ++course)
            if (!visit(visit, course)) return false;
        return true;
    }

    // Kahn 拓扑排序。可完成课程的数量必须等于顶点总数。
    bool canFinish2(int numCourses, ds::Vector<ds::Vector<int>>& prerequisites) {
        ds::Vector<ds::Vector<int>> edges(numCourses);
        ds::Vector<int> indegree(numCourses);
        for (const auto& p : prerequisites) {
            edges[p[1]].push_back(p[0]);
            ++indegree[p[0]];
        }
        ds::Queue<int> ready;
        for (int course = 0; course < numCourses; ++course)
            if (!indegree[course]) ready.enqueue(course);
        int completed = 0;
        while (!ready.empty()) {
            int course = ready.front();
            ready.dequeue();
            ++completed;
            for (int next : edges[course])
                if (--indegree[next] == 0) ready.enqueue(next);
        }
        return completed == numCourses;
    }

    bool canFinish(int numCourses, ds::Vector<ds::Vector<int>>& prerequisites) {
        return canFinish2(numCourses, prerequisites);
    }
};
