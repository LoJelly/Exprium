#define _USE_MATH_DEFINES

#include <math.h>
#include <float.h>
#include <ctype.h>
#include "exprium.h"
#include "dynamic_map_spellbook.h"

static int init_predefined_values(exprium_context *context)
{
	dynmaps_init(&context->variables);
	if(context->variables.alloc_failure)
	{
		vl_log(context->logger, VL_ERROR, "Failed to allocate memory for variables registry in exprium_context!\n");
		return 0;
	}

	dynmaps_init(&context->simple_functions);
	if(context->simple_functions.alloc_failure)
	{
		dynmaps_free_strkey(&context->variables);
		vl_log(context->logger, VL_ERROR, "Failed to allocate memory for simple functions registry in exprium_context!\n");
		return 0;
	}

	dynmaps_init(&context->advanced_functions);
	if(context->advanced_functions.alloc_failure)
	{
		dynmaps_free_strkey(&context->variables);
		dynmaps_free_strkey(&context->simple_functions);
		vl_log(context->logger, VL_ERROR, "Failed to allocate memory for advanced functions registry in exprium_context!\n");
		return 0;
	}

	// define some variables (these are constants)
	if(!exprium_define_variable(context, "E", M_E))
		return 0;
	if(!exprium_define_variable(context, "PI", M_PI))
		return 0;
	if(!exprium_define_variable(context, "INFINITY", INFINITY))
		return 0;
	if(!exprium_define_variable(context, "NAN", NAN))
		return 0;
	if(!exprium_define_variable(context, "INT_MAX", INT_MAX))
		return 0;
	if(!exprium_define_variable(context, "UINT_MAX", UINT_MAX))
		return 0;
	if(!exprium_define_variable(context, "FLOAT_MAX", FLT_MAX))
		return 0;
	if(!exprium_define_variable(context, "DOUBLE_MAX", DBL_MAX))
		return 0;
	if(!exprium_define_variable(context, "INT_MIN", INT_MIN))
		return 0;
	if(!exprium_define_variable(context, "UINT_MIN", 0))
		return 0;
	if(!exprium_define_variable(context, "FLOAT_MIN", FLT_MIN))
		return 0;
	if(!exprium_define_variable(context, "DOUBLE_MIN", DBL_MIN))
		return 0;

	// define simple functions
	if(!exprium_define_simple_function(context, "factorial", exprium_factorial))
		return 0;
	if(!exprium_define_simple_function(context, "to_rads", exprium_to_rads))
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
	if(!exprium_define_advanced_function(context, "mod", EXPRIUM_DOUBLE, 2, exprium_mod))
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

	dynmaps_free_strkey(&context->variables);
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
double exprium_mod(double *values, size_t num_values)
{
	if(num_values != 2)
		return 0.0;

	return fmod(values[0], values[1]);
}

int exprium_define_variable(exprium_context *context, const char *name, double value)
{
	if(!context)
		return 0;

	dynmaps_set_strkey(&context->variables, name, value);
	if(context->variables.alloc_failure)
	{
		vl_log(context->logger, VL_ERROR, "Failed to define variable: '%s'. An allocation error occurred!\n", name);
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

static const char *find_ending_paren(const char *str)
{
	size_t depth = 0;

	for(const char *p = str; *p; ++p)
	{
		if(*p == '(')
			depth++;
		else if(*p == ')')
		{
			depth--;

			if(depth == 0)
				return p + 1;
		}
	}

	return NULL;
}

static char peek_char(const char **str)
{
	while(**str && isspace(**str))
		(*str)++;
	return **str;
}
static char get_char(const char **str)
{
	while(**str && isspace(**str))
		(*str)++;
	return *(*str)++;
}
static int parse_terms(exprium_context*, const char**, double*);
static int parse_bitwise_ops(exprium_context *context, const char **expr, double *out_result)
{
	if(!parse_terms(context, expr, out_result))
		return 0;

	char peeked = peek_char(expr);
	while(peeked == '|' || peeked == '&' || peeked == '^' || peeked == '<' || peeked == '>')
	{
		char op = get_char(expr);

		char bitshift[3] = {0};
		if(op == '<')
			strcpy(bitshift, "<<");
		else if(op == '>')
			strcpy(bitshift, ">>");
		size_t bs_len = strlen(bitshift);
		if(bs_len > 0)
			get_char(expr);

		double next_val = 0.0;
		if(!parse_terms(context, expr, &next_val))
			return 0;

		int i = (int) *out_result;
		int next_val_i = (int) next_val;
		if(bs_len > 0)
		{
			if(op == '<')
				i <<= next_val_i;
			else if(op == '>')
				i >>= next_val_i;
		}
		else
		{
			if(op == '|')
				i |= next_val_i;
			else if(op == '&')
				i &= next_val_i;
			else if(op == '^')
				i ^= next_val_i;
		}

		*out_result = i;

		peeked = peek_char(expr);
	}

	return 1;
}
static int parse_expression(exprium_context*, const char**, double*);
static int parse_factor(exprium_context *context, const char **expr, double *out_result)
{
	// TODO check for is_string(*expr)?

	// first, find any wrapped expressions
	const char *start = *expr;

	char c = peek_char(expr);
	if(c == '(')
	{
		char next = get_char(expr);

		if(!parse_expression(context, expr, out_result))
			return 0;

		if(peek_char(expr) == ')')
		{
			get_char(expr);
			return 1;
		}
		else
			return 0;
	}

	// see if it's just a normal number
	if(isdigit(c) || c == '-' || c == '.')
	{
		char *end = NULL;
		double v = strtod(*expr, &end);
		if(end == *expr)
			return 0;
		*expr = end;
		*out_result = v;
		return 1;
	}

	// see if user provided a function or variable
	if(isalpha(c))
	{
		// copy the value the user typed (TODO use 256 or malloc?)
		char value[EXPRIUM_BUF_SIZE] = {0};
		size_t i = 0;
		// copy all chars until a non-alpha char is found (excluding underscore)
		while(**expr && (isalpha(**expr) || **expr == '_'))
			value[i++] = *(*expr)++;
		value[i] = '\0';

		// now 'value' holds the exact function name or variable the user typed out, now it has to be matched

		// TODO this is where snaky_strings tried to parse it as an attribute

		// determine if it was a variable
		for(size_t i = 0; i < context->variables.size; ++i)
		{
			if(strcmp(value, context->variables.keys[i]) == 0)
			{
				*out_result = context->variables.values[i];
				return 1;
			}
		}

		// determine if it was a simple function
		for(size_t i = 0; i < context->simple_functions.size; ++i)
		{
			if(strcmp(value, context->simple_functions.keys[i]) == 0)
			{
				if(peek_char(expr) == '(')
				{
					char next = get_char(expr);

					if(!parse_expression(context, expr, out_result))
						return 0;

					if(peek_char(expr) == ')')
					{
						get_char(expr);
						exprium_simple_function fn = context->simple_functions.values[i].call;
						*out_result = fn(*out_result);
						return 1;
					}
					else
					{
						vl_log(context->logger, VL_ERROR, "Expected ')' after function: '%s'!\n", context->simple_functions.keys[i]);
						return 0;
					}
				}
				else
				{
					vl_log(context->logger, VL_ERROR, "Expected '(' after function: '%s'!\n", context->simple_functions.keys[i]);
					return 0;
				}
			}
		}

		// determine if it was an advanced function
		for(size_t i = 0; i < context->advanced_functions.size; ++i)
		{
			if(strcmp(value, context->advanced_functions.keys[i]) == 0)
			{
				if(peek_char(expr) == '(')
				{
					char next = get_char(expr);

					if(!parse_expression(context, expr, out_result))
						return 0;

					if(peek_char(expr) == ')')
					{
						const char *start_paren = *expr;

						char next = get_char(expr);

						char fn_args[EXPRIUM_MAX_ARGS][EXPRIUM_BUF_SIZE] = {0};
						size_t num_args = 0;

						char fn_arg[EXPRIUM_BUF_SIZE] = {0};
						size_t j = 0;

						const char *end_paren = find_ending_paren(start_paren);
						if(!end_paren)
						{
							vl_log(context->logger, VL_ERROR, "Expected matching ')' in string: '%s'!\n", start_paren);
							return 0;
						}

						// move until the matching ')' is found
						while(**expr && *expr != end_paren)
						{
							char next = peek_char(expr);

							// when one arg ends, or the current expr is about to end, save the current arg
							if(next == ',' || next == ')')
							{
								if(num_args >= EXPRIUM_MAX_ARGS)
								{
									vl_log(context->logger, VL_WARNING, "Max number of arguments reached!\n");
									return 0;
								}

								fn_arg[j] = '\0';
								strcpy(fn_args[num_args++], fn_arg);

								j = 0;

								// keep parsing args as long as the char was ','
								if(next == ',')
								{
									(*expr)++;
									continue;
								}
								// but if it was a ')', break loop
								else if(next == ')')
									break;
							}

							// otherwise add contents to current fn_arg buffer
							fn_arg[j++] = *(*expr)++;
						}

						// when the matching ')' is found, collect all the args parsed thus far and evaluate
						if(peek_char(expr) == ')')
						{
							// consume the ')'
							get_char(expr);

							exprium_function func_data = context->advanced_functions.values[i];

							// make sure args match (unless num_args is 0)
							if(num_args != 0 && num_args != func_data.num_args)
							{
								vl_log(context->logger, VL_ERROR, "The function '%s' expects %zu arguments but received %zu!\n", context->advanced_functions.keys[i], func_data.num_args, num_args);
								return 0;
							}

							// convert fn_args to a const char* array
							const char *fn_args_ptr[num_args];
							for(size_t i = 0; i < num_args; ++i)
								fn_args_ptr[i] = fn_args[i];

							// now create a duplicate array holding the double equivalents of the string args
							double doubles[num_args];
							for(size_t i = 0; i < num_args; ++i)
							{
								if(!parse_expression(context, &fn_args_ptr[i], &doubles[i]))
								{
									vl_log(context->logger, VL_ERROR, "Failed to parse value: '%s'!\n", fn_args_ptr[i]);
									return 0;
								}
							}

							// determine function signature
							switch(func_data.return_type)
							{
								case EXPRIUM_CHAR:
								{
									char (*fn_ptr) (double*, size_t) = func_data.call;
									*out_result = fn_ptr(doubles, num_args);
								}
								case EXPRIUM_BOOL:
								{
									bool (*fn_ptr) (double*, size_t) = func_data.call;
									*out_result = fn_ptr(doubles, num_args);
								}
								case EXPRIUM_INT:
								{
									int (*fn_ptr) (double*, size_t) = func_data.call;
									*out_result = fn_ptr(doubles, num_args);
								}
								case EXPRIUM_UINT:
								{
									unsigned int (*fn_ptr) (double*, size_t) = func_data.call;
									*out_result = fn_ptr(doubles, num_args);
								}
								case EXPRIUM_FLOAT:
								{
									float (*fn_ptr) (double*, size_t) = func_data.call;
									*out_result = fn_ptr(doubles, num_args);
								}
								case EXPRIUM_DOUBLE:
								{
									double (*fn_ptr) (double*, size_t) = func_data.call;
									*out_result = fn_ptr(doubles, num_args);
								}
								default:
									vl_log(context->logger, VL_ERROR, "Invalid return type: %d!\n", func_data.return_type);
									return 0;
							}

							return 1;
						}
						else
						{
							vl_log(context->logger, VL_ERROR, "Expected ')' after function: '%s'!\n", context->advanced_functions.keys[i]);
							return 0;
						}
					}
					else
					{
						vl_log(context->logger, VL_ERROR, "Expected ')' after function: '%s'!\n", context->advanced_functions.keys[i]);
						return 0;
					}
				}
				else
				{
					vl_log(context->logger, VL_ERROR, "Expected '(' after function: '%s'!\n", context->advanced_functions.keys[i]);
					return 0;
				}
			}
		}
	}

	vl_log(context->logger, VL_ERROR, "Failed to parse expression: '%s'!\n", start);
	return 0;
}
static int parse_terms(exprium_context *context, const char **expr, double *out_result)
{
	if(!parse_factor(context, expr, out_result))
		return 0;

	char peeked = peek_char(expr);
	while(peeked == '*' || peeked == '/' || peeked == '%')
	{
		char op = get_char(expr);

		double next_val = 0.0;
		if(!parse_factor(context, expr, &next_val))
			return 0;

		if(op == '*')
			*out_result *= next_val;
		else if(op == '/')
		{
			if(next_val == 0)
			{
				vl_log(context->logger, VL_WARNING, "Cannot divide by 0!\n");
				return 0;
			}

			*out_result /= next_val;
		}
		else if(op == '%')
		{
			int i = (int) *out_result;
			i %= (int) next_val;
			*out_result = i;
		}

		peeked = peek_char(expr);
	}

	return 1;
}
static int parse_expression(exprium_context *context, const char **expr, double *out_result)
{
	if(!parse_bitwise_ops(context, expr, out_result))
		return 0;

	// check for lowest precedence operators like '-' and '+'
	char peeked = peek_char(expr);
	while(peeked == '+' || peeked == '-')
	{
		char op = get_char(expr);

		double next_val = 0.0;
		if(!parse_bitwise_ops(context, expr, &next_val))
			return 0;
		if(op == '+')
			*out_result += next_val;
		else if(op == '-')
			*out_result -= next_val;

		peeked = peek_char(expr);
	}

	return 1;
}
int exprium_eval(exprium_context *context, const char *expr, exprium_data_type data_type, void *out_result)
{
	if(!context)
		return 0;

	// evaluate to a double first:
	double result = 0.0;
	if(!parse_expression(context, &expr, &result))
		return 0;

	// then convert to the specified type:
	switch(data_type)
	{
		case EXPRIUM_CHAR:
			*(char*) out_result = result;
			break;
		case EXPRIUM_BOOL:
			*(bool*) out_result = result;
			break;
		case EXPRIUM_INT:
			*(int*) out_result = result;
			break;
		case EXPRIUM_UINT:
			*(unsigned int*) out_result = result;
			break;
		case EXPRIUM_FLOAT:
			*(float*) out_result = result;
			break;
		case EXPRIUM_DOUBLE:
			*(double*) out_result = result;
			break;
		default:
			vl_log(context->logger, VL_ERROR, "Unknown data type: %d!\n", data_type);
			return 0;
	}

	return 1;
}
