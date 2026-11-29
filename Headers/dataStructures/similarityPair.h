#pragma once

#include "../allowedLib.h"

class MinHeap;

// One document pair for the similarity report
class SimilarityPair
{

    friend class MinHeap;

private:

    double score;    // Bloom estimate, used as the heap key

    double exact;    // exact containment, printed beside the estimate

    int visitNumber; // order the pair was visited, for the tie-break

    int firstFileID;

    int secondFileID;

public:

    SimilarityPair(double score = 0, double exact = 0, int visitNumber = 0, int firstFileID = 0, int secondFileID = 0)
    {

        this->score = score;
        this->exact = exact;
        this->visitNumber = visitNumber;
        this->firstFileID = firstFileID;
        this->secondFileID = secondFileID;

    }

    double getScore() const
    {

        return this->score;

    }

    double getExact() const
    {

        return this->exact;

    }

    int getVisitNumber() const
    {

        return this->visitNumber;

    }

    int getFirstFileID() const
    {

        return this->firstFileID;

    }

    int getSecondFileID() const
    {

        return this->secondFileID;

    }

    void setScore(double s)
    {

        this->score = s;

    }

    void setExact(double e)
    {

        this->exact = e;

    }

    void setVisitNumber(int vn)
    {

        this->visitNumber = vn;

    }

    void setFirstFileID(int f1)
    {

        this->firstFileID = f1;

    }

    void setSecondFileID(int f2)
    {

        this->secondFileID = f2;

    }

};
