#pragma once

#include "../allowedLib.h"

// One document pair for the similarity report
class SimilarityPair
{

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

    void setScore(double newScore)
    {

        this->score = newScore;

    }

    void setExact(double newExact)
    {

        this->exact = newExact;

    }

    void setVisitNumber(int newVisitNumber)
    {

        this->visitNumber = newVisitNumber;

    }

    void setFirstFileID(int newFirstFileID)
    {

        this->firstFileID = newFirstFileID;

    }

    void setSecondFileID(int newSecondFileID)
    {

        this->secondFileID = newSecondFileID;

    }

};
