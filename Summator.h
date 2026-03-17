#pragma once
class Summator {
public:
    virtual long long transform(int i) const; 
    long long sum(int N) const;               
    virtual ~Summator() = default;
};

