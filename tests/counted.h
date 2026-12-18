#pragma once

class Counted
{
  private:
    int value_;
    inline static int constructed_ = 0;
    inline static int destroyed_ = 0;

  public:
    explicit Counted(int val) : value_(val)
    {
        ++constructed_;
    }

    // Copy constructor
    Counted(const Counted& other) : value_(other.value_)
    {
        ++constructed_;
    }

    ~Counted()
    {
        ++destroyed_;
    }

    static void reset()
    {
        constructed_ = 0;
        destroyed_ = 0;
    }

    int value() const
    {
        return value_;
    }

    static int constructed()
    {
        return constructed_;
    }

    static int destroyed()
    {
        return destroyed_;
    }

    static int alive()
    {
        return constructed_ - destroyed_;
    }
};
