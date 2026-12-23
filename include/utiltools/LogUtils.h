#pragma once
#include "log4cplus/ndc.h"
#include "log4cplus/configurator.h"
#include "iomanip"
#include "log4cplus/layout.h"
#include <log4cplus/consoleappender.h>
#include <log4cplus/loggingmacros.h>
#include <log4cplus/logger.h>
#include <log4cplus/configurator.h>
#include <log4cplus/loglevel.h>
#include <log4cplus/loggingmacros.h>
#include <log4cplus/fileappender.h>
#include <log4cplus/helpers/loglog.h>

#ifdef _MSC_VER
#include <log4cplus/initializer.h>
#else
#endif

using namespace log4cplus;
using namespace log4cplus::helpers;

static Logger logger_ = Logger::getInstance(LOG4CPLUS_TEXT("3dlog"));
//ÈÕÖ¾·â×°
#define LOG_RPENGINE_TRACE(msg)   LOG4CPLUS_TRACE(logger_,msg)
#define LOG_RPENGINE_DEBUG(msg)   LOG4CPLUS_DEBUG(logger_,msg)
#define LOG_RPENGINE_INFO(msg)    LOG4CPLUS_INFO(logger_,msg)
#define LOG_RPENGINE_WARNING(msg) LOG4CPLUS_WARN(logger_,msg)
#define LOG_RPENGINE_ERROR(msg)   LOG4CPLUS_ERROR(logger_,msg)

#define LOG_RPENGINE_TRACE_FMT(logFmt, ...)   LOG4CPLUS_TRACE_FMT(logger_,logFmt,##__VA_ARGS__)
#define LOG_RPENGINE_DEBUG_FMT(logFmt, ...)   LOG4CPLUS_DEBUG_FMT(logger_,logFmt,##__VA_ARGS__)
#define LOG_RPENGINE_INFO_FMT(logFmt, ...)    LOG4CPLUS_INFO_FMT(logger_,logFmt,##__VA_ARGS__)
#define LOG_RPENGINE_WARNING_FMT(logFmt, ...) LOG4CPLUS_WARN_FMT(logger_,logFmt,##__VA_ARGS__)
#define LOG_RPENGINE_ERROR_FMT(logFmt, ...)   LOG4CPLUS_ERROR_FMT(logger_,logFmt,##__VA_ARGS__)


