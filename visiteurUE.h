#ifndef VISITEURUE_H
#define VISITEURUE_H

class ueSimple;
class ueComposee;
class ueAChoix;

class visiteurUE
{
    public:
    virtual ~visiteurUE() = default;

    virtual void visiterUESimple(const ueSimple& u) = 0;
    virtual void visiterUEComposee(const ueComposee& u) = 0;
    virtual void visiterUEAChoix(const ueAChoix& u) = 0;
};

#endif // VISITEURUE_H
