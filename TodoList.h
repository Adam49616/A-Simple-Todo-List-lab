#pragma once
#ifndef TODO_LIST_H
#define TODO_LIST_H

#include <vector>
#include <string>
using namespace std;

class TodoList {
private:
    struct Task {
        string name;
        bool completed;
    };

    vector<Task> tasks;

public:
    void add(string taskName) {
        if (taskName.empty()) return;
        tasks.push_back({ taskName, false });
    }

    void complete(string taskName) {
        for (auto& t : tasks) {
            if (t.name == taskName) {
                t.completed = true;
                return;
            }
        }
    }

    vector<string> all() {
        vector<string> result;
        for (auto& t : tasks) {
            result.push_back(t.name);
        }
        return result;
    }

    vector<string> complete() {
        vector<string> result;
        for (auto& t : tasks) {
            if (t.completed) result.push_back(t.name);
        }
        return result;
    }

    vector<string> incomplete() {
        vector<string> result;
        for (auto& t : tasks) {
            if (!t.completed) result.push_back(t.name);
        }
        return result;
    }

    void clear() {
        tasks.clear();
    }
};

#endif