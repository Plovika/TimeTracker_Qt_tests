#pragma once

#include <QString>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void update(const QString& message) = 0;
};
