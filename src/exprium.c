#define _USE_MATH_DEFINES

#ifdef _WIN32
	#include <windows.h>
#else
	#include <unistd.h>
	#include <termios.h>
	#include <sys/ioctl.h>
#endif

#include <math.h>
#include <float.h>
#include <ctype.h>
#include "exprium.h"
#include "dynamic_array_spellbook.h"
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
		// copy all characters until a whitespace or valid symbol is found
		while(**expr && i < sizeof(value) - 1 && !isspace(**expr) &&
				**expr != '+' && **expr != '-' && **expr != '/' && **expr != '*' &&
				**expr != '%' && **expr != '<' && **expr != '>' && **expr != '^' &&
				**expr != '&' && **expr != '|' && **expr != '(' && **expr != ')')
			value[i++] = *(*expr)++;
		value[i] = '\0';

		// now 'value' holds the exact function name or variable the user typed out, now it has to be matched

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
					const char *start_paren = *expr;

					char next = get_char(expr);

					char fn_args[EXPRIUM_MAX_ARGS][EXPRIUM_BUF_SIZE] = {0};
					size_t num_args = 0;

					char fn_arg[EXPRIUM_BUF_SIZE] = {0};
					size_t j = 0;

					const char *end_paren = find_ending_paren(start_paren);
					if(!end_paren)
					{
						vl_log(context->logger, VL_ERROR, "Expected ')' after function: '%s'!\n", context->advanced_functions.keys[i]);
						return 0;
					}

					while(**expr && *expr != end_paren)
					{
						char next = peek_char(expr);

						// when the current function is ending or a new arg starts, save the current arg
						if(*expr == end_paren - 1 || next == ',')
						{
							if(num_args >= EXPRIUM_MAX_ARGS)
							{
								vl_log(context->logger, VL_WARNING, "Max number of arguments reached in function call: '%s'!\n", context->advanced_functions.keys[i]);
								break;
							}

							// save the argument
							fn_arg[j] = '\0';
							strcpy(fn_args[num_args++], fn_arg);

							// reset j so the next argument can be built
							j = 0;

							// if next was ',' move to next char and continue
							if(next == ',')
							{
								(*expr)++;
								continue;
							}
							// else (*expr == end_paren - 1), break
							else
								break;
						}

						// otherwise, save the current char to the current arg
						fn_arg[j++] = *(*expr)++;
					}

					// make sure the function ended
					if(peek_char(expr) == ')')
					{
						// consume the ')'
						get_char(expr);

						// build the function data
						exprium_function *function = &context->advanced_functions.values[i];

						// validate the number of args match
						if(num_args != function->num_args)
						{
							vl_log(context->logger, VL_ERROR, "The function '%s' expects %zu arguments but received %zu!\n", context->advanced_functions.keys[i], function->num_args, num_args);
							return 0;
						}

						// convert fn_args to a const char* array
						const char *fn_args_ptr[num_args];

						for(size_t i = 0; i < num_args; ++i)
							fn_args_ptr[i] = fn_args[i];

						// now create another array holding the double equivalents of the arguments
						double doubles[num_args];
						for(size_t i = 0; i < num_args; ++i)
						{
							if(!parse_expression(context, &fn_args_ptr[i], &doubles[i]))
							{
								vl_log(context->logger, VL_ERROR, "Failed to parse value in expression: '%s'!\n", fn_args_ptr[i]);
								return 0;
							}
						}

						// build the function signature:
						switch(function->return_type)
						{
							case EXPRIUM_CHAR:
							{
								char (*fn_ptr) (double*, size_t) = function->call;
								*out_result = fn_ptr(doubles, num_args);
								break;
							}
							case EXPRIUM_UCHAR:
							{
								unsigned char (*fn_ptr) (double*, size_t) = function->call;
								*out_result = fn_ptr(doubles, num_args);
								break;
							}
							case EXPRIUM_BOOL:
							{
								bool (*fn_ptr) (double*, size_t) = function->call;
								*out_result = fn_ptr(doubles, num_args);
								break;
							}
							case EXPRIUM_INT:
							{
								int (*fn_ptr) (double*, size_t) = function->call;
								*out_result = fn_ptr(doubles, num_args);
								break;
							}
							case EXPRIUM_UINT:
							{
								unsigned int (*fn_ptr) (double*, size_t) = function->call;
								*out_result = fn_ptr(doubles, num_args);
								break;
							}
							case EXPRIUM_FLOAT:
							{
								float (*fn_ptr) (double*, size_t) = function->call;
								*out_result = fn_ptr(doubles, num_args);
								break;
							}
							case EXPRIUM_DOUBLE:
							{
								double (*fn_ptr) (double*, size_t) = function->call;
								*out_result = fn_ptr(doubles, num_args);
								break;
							}
							default:
								vl_log(context->logger, VL_ERROR, "Unknown return type: %d!\n", function->return_type);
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
		case EXPRIUM_UCHAR:
			*(unsigned char*) out_result = result;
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

int exprium_graph(exprium_context *context, const char *equation, const char *var, double start, double end, double step, exprium_graph_info *graph)
{
	if(!context || !graph)
		return 0;

	graph->equation = equation;
	graph->step = step;
	graph->start = start;
	graph->end = end;

	double curr_value = start;
	// keep looping until the end value is reached
	while(curr_value <= end)
	{
		// the x value becomes curr_value
		double x = curr_value;

		// define the variable using 'var'
		if(!exprium_define_variable(context, var, x))
			return 0;

		// the y value becomes the result of the equation when curr_value is plugged in:
		double y = 0;
		if(!exprium_eval(context, equation, EXPRIUM_DOUBLE, &y))
			return 0;

		// add point to graph
		exprium_point point = { x, y };
		dynas_add(graph, point);
		if(graph->alloc_failure)
		{
			vl_log(context->logger, VL_ERROR, "Allocation error while graphing!\n");
			return 0;
		}

		// move to next point using step value
		curr_value += step;
	}

	return 1;
}

void exprium_get_graph_points(exprium_graph_info *graph, exprium_graph_points *out_points)
{
	if(!graph || !out_points)
		return;

	// populate 'grid' in out_points info:
	memset(out_points->grid, ' ', sizeof(out_points->grid));

	// origin is at center of grid:
	int origin_x = EXPRIUM_GRAPH_SIZE / 2;
	int origin_y = origin_x;

	// add the vertical axis to the grid
	for(int y = 0; y < EXPRIUM_GRAPH_SIZE; ++y)
		out_points->grid[y][origin_x] = '|';

	// add the horizontal axis to the grid
	for(int x = 0; x < EXPRIUM_GRAPH_SIZE; ++x)
		out_points->grid[origin_y][x] = '-';

	// put a '+' at the origin
	out_points->grid[origin_y][origin_x] = '+';

	// figure out the max points
	double max_abs_x = 0.0;
	double max_abs_y = 0.0;
	for(size_t i = 0; i < graph->size; ++i)
	{
		// get the point at i
		exprium_point *point = &graph->data[i];

		double ax = fabs(point->x);
		double ay = fabs(point->y);

		if(ax > max_abs_x)
			max_abs_x = ax;
		if(ay > max_abs_y)
			max_abs_y = ay;
	}

	int half_w = (EXPRIUM_GRAPH_SIZE / 2) < (EXPRIUM_GRAPH_SIZE - 1 - (EXPRIUM_GRAPH_SIZE / 2)) ? (EXPRIUM_GRAPH_SIZE / 2) : (EXPRIUM_GRAPH_SIZE - 1 - (EXPRIUM_GRAPH_SIZE / 2));
	int half_h = (EXPRIUM_GRAPH_SIZE / 2) < (EXPRIUM_GRAPH_SIZE - 1 - (EXPRIUM_GRAPH_SIZE / 2)) ? (EXPRIUM_GRAPH_SIZE / 2) : (EXPRIUM_GRAPH_SIZE - 1 - (EXPRIUM_GRAPH_SIZE / 2));

	// calculate scale (while also preventing division by 0)
	double scale_x = (max_abs_x > 0.0) ? (double) half_w / max_abs_x : 0.0;
	double scale_y = (max_abs_y > 0.0) ? (double) half_h / max_abs_y : 0.0;

	// print the points
	for(size_t i = 0; i < graph->size; ++i)
	{
		// get the point at i
		exprium_point *point = &graph->data[i];

		int pt_x = (int) lround((double) origin_x + point->x * scale_x);
		int pt_y = (int) lround((double) origin_y - point->y * scale_y);

		if(pt_x >= 0 && pt_x < EXPRIUM_GRAPH_SIZE && pt_y >= 0 && pt_y < EXPRIUM_GRAPH_SIZE)
			out_points->grid[pt_y][pt_x] = '*';
	}

	// null-terminate all strings
	for(size_t y = 0; y < EXPRIUM_GRAPH_SIZE; ++y)
		out_points->grid[y][EXPRIUM_GRAPH_SIZE - 1] = '\0';
}
