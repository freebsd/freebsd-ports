/*
 * Replacement for the rxp.h, that came with speech_tools' bundled copy of
 * RXP: pull in the headers of the textproc/rxp port instead.  Both
 * speech_tools' XML_Parser.h and festival's ttsxml.cc include it.
 */
#ifndef _RXP_H
#define _RXP_H

#if defined(__cplusplus)
extern "C" {
#endif

#include <rxp/charset.h>
#include <rxp/string16.h>
#include <rxp/dtd.h>
#include <rxp/input.h>
#include <rxp/xmlparser.h>
#include <rxp/stdio16.h>

#if defined(__cplusplus)
}
#endif

#endif /* _RXP_H */
