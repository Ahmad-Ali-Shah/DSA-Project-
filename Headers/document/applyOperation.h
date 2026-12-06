#pragma once

#include "../allowedLib.h"
#include "avl.h"
#include "operation.h"

class OperationApplier
{

public:

    OperationApplier()
    {

    }

    bool applyInternal(AVLTree &document, const Operation &operation) const
    {


        if (operation.getType() == InsertLine)
        {


            int position = 1; 


            if (operation.getPrevLineID() != 0)
            {


                linenode *anchor = document.findByID(operation.getPrevLineID());


                if (!anchor)
                {

                    return false;

                }


                position = document.rank(anchor) + 1;




            }


            return document.insertWithID(position, operation.getLineID(), operation.getNewText(), operation.getNewAuthor());


        }


        linenode *target = document.findByID(operation.getLineID());


        if (!target)

        {

            return false;

        }

        if (operation.getType() == DeleteLine)

        {

            linenode *removed = document.deleteLine(document.rank(target));

            delete removed;

            return true;


        }

        // EditLine

        target->setText(operation.getNewText());
        
        target->setAuthor(operation.getNewAuthor());
        
        return true;

    }

    bool apply(AVLTree &document, const Operation &operation)
    {

        OperationApplier applier;

        return applier.applyInternal(document, operation);


    }

};
