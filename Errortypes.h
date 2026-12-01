#pragma once
#ifndef ERRORTYPES_H
#define ERRORTYPES_H
enum ErrorType
{
    NEGATIVE_NUMBER
};
inline const char* getErrorMessage(ErrorType error)
{
    switch (error)
    {
    case NEGATIVE_NUMBER:
        return "Luku ei saa olla negatiivinen!";
    default:
        return "Tuntematon virhe.";
    }
}
#endif