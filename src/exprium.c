#define _USE_MATH_DEFINES

#include <math.h>
#include <float.h>
#include "exprium.h"
#include "dynamic_map_spellbook.h"

static int init_predefined_values(exprium_context *context)
{
	dynmaps_init(&context->constants);
	if(context->constants.alloc_failure)
	{
		vl_log(context->logger, VL_ERROR, "Failed to allocate memory for constants registry in exprium_context!\n");
		return 0;
	}

	dynmaps_init(&context->simple_functions);
	if(context->simple_functions.alloc_failure)
	{
		dynmaps_free_strkey(&context->constants);
		vl_log(context->logger, VL_ERROR, "Failed to allocate memory for simple functions registry in exprium_context!\n");
		return 0;
	}

	dynmaps_init(&context->advanced_functions);
	if(context->advanced_functions.alloc_failure)
	{
		dynmaps_free_strkey(&context->constants);
		dynmaps_free_strkey(&context->simple_functions);
		vl_log(context->logger, VL_ERROR, "Failed to allocate memory for advanced functions registry in exprium_context!\n");
		return 0;
	}

	// define constants
	if(!exprium_define_constant(context, "E", M_E))
		return 0;
	if(!exprium_define_constant(context, "PI", M_PI))
		return 0;
	if(!exprium_define_constant(context, "INFINITY", INFINITY))
		return 0;
	if(!exprium_define_constant(context, "NAN", NAN))
		return 0;
	if(!exprium_define_constant(context, "INT_MAX", INT_MAX))
		return 0;
	if(!exprium_define_constant(context, "UINT_MAX", UINT_MAX))
		return 0;
	if(!exprium_define_constant(context, "FLOAT_MAX", FLT_MAX))
		return 0;
	if(!exprium_define_constant(context, "DOUBLE_MAX", DBL_MAX))
		return 0;
	if(!exprium_define_constant(context, "INT_MIN", INT_MIN))
		return 0;
	if(!exprium_define_constant(context, "UINT_MIN", 0))
		return 0;
	if(!exprium_define_constant(context, "FLOAT_MIN", FLT_MIN))
		return 0;
	if(!exprium_define_constant(context, "DOUBLE_MIN", DBL_MIN))
		return 0;

	// define simple functions
	if(!exprium_define_simple_function(context, "factorial", exprium_factorial))
		return 0;
	if(!exprium_define_simple_function(context, "rads", exprium_to_rads))
		return 0;
	if(!exprium_define_simple_function(context, "sin", sin))
		return 0;
	if(!exprium_define_simple_function(context, "cos", cos))
		return 0;
	if(!exprium_define_simple_function(context, "tan", tan))
		return 0;
	if(!exprium_define_simple_function(context, "sqrt", sqrt))
		return 0;
	if(!exprium_define_simple_function(context, "round", round))
		return 0;
	if(!exprium_define_simple_function(context, "floor", floor))
		return 0;
	if(!exprium_define_simple_function(context, "ceil", ceil))
		return 0;
	if(!exprium_define_simple_function(context, "abs", exprium_abs))
		return 0;

	// define advanced functions
	if(!exprium_define_advanced_function(context, "pow", EXPRIUM_DOUBLE, 2, exprium_pow))
		return 0;
	if(!exprium_define_advanced_function(context, "max", EXPRIUM_DOUBLE, 0, exprium_max))
		return 0;
	if(!exprium_define_advanced_function(context, "min", EXPRIUM_DOUBLE, 0, exprium_min))
		return 0;
	if(!exprium_define_advanced_function(context, "dist", EXPRIUM_DOUBLE, 4, exprium_dist))
		return 0;
	if(!exprium_define_advanced_function(context, "log", EXPRIUM_DOUBLE, 2, exprium_log))
		return 0;

	return 1;
}
exprium_context *exprium_create()
{
	exprium_context *context = calloc(1, sizeof(exprium_context));
	if(!context)
		return NULL;

	// initialize VibrantLogs instance
	context->logger = vl_create();
	if(!context->logger)
	{
		free(context);
		return NULL;
	}

	if(!init_predefined_values(context))
	{
		vl_destroy(context->logger);
		free(context);
		return NULL;
	}

	vl_log(context->logger, VL_IMPORTANT, "Exprium context successfully initialized!\n");

	return context;
}
exprium_context *exprium_create_custom_config(vl_config *config)
{
	if(!config)
		return NULL;

	exprium_context *context = calloc(1, sizeof(exprium_context));
	if(!context)
		return NULL;

	context->logger = vl_create_custom_config(config);
	if(!context->logger)
	{
		free(context);
		return NULL;
	}

	if(!init_predefined_values(context))
	{
		vl_destroy(context->logger);
		free(context);
		return NULL;
	}

	vl_log(context->logger, VL_IMPORTANT, "Exprium context successfully initialized!\n");

	return context;
}
void exprium_destroy(exprium_context *context)
{
	if(!context)
		return;

	dynmaps_free_strkey(&context->constants);
	dynmaps_free_strkey(&context->simple_functions);
	dynmaps_free_strkey(&context->advanced_functions);

	vl_log(context->logger, VL_IMPORTANT, "Exprium context successfully destroyed!\n");

	vl_destroy(context->logger);
	free(context);
}

double exprium_factorial(double n)
{
	unsigned int un = n;

	if(un == 0)
		return 1.0;

	double result = un;
	while(un > 1)
		result *= (un -= 1);

	return result;
}
double exprium_to_rads(double n)
{
	return n * (M_PI / 180.0);
}
double exprium_abs(double n)
{
	int in = n;
	return abs(in);
}
double exprium_pow(double *values, size_t num_values)
{
	if(num_values != 2)
		return 0.0;

	return pow(values[0], values[1]);
}
double exprium_max(double *values, size_t num_values)
{
	if(num_values == 0)
		return 0.0;

	// max starts out at first value
	double m = values[0];

	for(size_t i = 0; i < num_values; ++i)
	{
		if(values[i] > m)
			m = values[i];
	}

	return m;
}
double exprium_min(double *values, size_t num_values)
{
	if(num_values == 0)
		return 0.0;

	// min starts out at first value
	double m = values[0];

	for(size_t i = 0; i < num_values; ++i)
	{
		if(values[i] < m)
			m = values[i];
	}

	return m;
}
double exprium_dist(double *values, size_t num_values)
{
	if(num_values != 4)
		return 0.0;

	double x1 = values[0];
	double y1 = values[1];
	double x2 = values[2];
	double y2 = values[3];

	return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}
double exprium_log(double *values, size_t num_values)
{
	if(num_values != 2)
		return 0.0;

	double base = values[0];
	double x = values[1];

	if(x <= 0 || base <= 0 || base == 1.0)
		return 0.0;

	return log(x) / log(base);
}

int exprium_define_constant(exprium_context *context, const char *name, double value)
{
	if(!context)
		return 0;

	dynmaps_set_strkey(&context->constants, name, value);
	if(context->constants.alloc_failure)
	{
		vl_log(context->logger, VL_ERROR, "Failed to define constant: '%s'. An allocation error occurred!\n", name);
		return 0;
	}

	return 1;
}
int exprium_define_simple_function(exprium_context *context, const char *name, exprium_simple_function function)
{
	if(!context)
		return 0;

	if(!function)
	{
		vl_log(context->logger, VL_ERROR, "Cannot define a NULL simple function! ('function' is NULL)!\n");
		return 0;
	}

	exprium_function func = {0};
	func.call = function;
	func.num_args = 1;
	func.return_type = EXPRIUM_DOUBLE;

	dynmaps_set_strkey(&context->simple_functions, name, func);
	if(context->simple_functions.alloc_failure)
	{
		vl_log(context->logger, VL_ERROR, "Failed to define simple function: '%s'. An allocation error occurred!\n", name);
		return 0;
	}

	return 1;
}
int exprium_define_advanced_function(exprium_context *context, const char *name, exprium_data_type return_type, size_t num_args, void *call)
{
	if(!context)
		return 0;

	if(!call)
	{
		vl_log(context->logger, VL_ERROR, "Cannot define a NULL advanced function! ('call' is NULL)!\n");
		return 0;
	}

	exprium_function func = {0};
	func.call = call;
	func.num_args = num_args;
	func.return_type = return_type;

	dynmaps_set_strkey(&context->advanced_functions, name, func);
	if(context->advanced_functions.alloc_failure)
	{
		vl_log(context->logger, VL_ERROR, "Failed to define advanced function: '%s'. An allocation error occurred!\n", name);
		return 0;
	}

	return 1;
}
