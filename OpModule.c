/*
 * CairoDSL
 * Copyright (C) 2026 Damien Warin
 *
 * SPDX-License-Identifier: GPL-3.0-only
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License
 * version 3 only, as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program. If not, see <https://www.gnu.org/licenses/>.
 */


#include <OpModule.h>
#include <stdio.h>
#include <log.h>

void OpModule_init(OpModule *self)
{
	self->ctx = NULL;
	self->root = (OpCanvaBloc*)OpCanvaBloc_new();
	String_init(&self->name);
	self->number_of_arguments = 0;
	self->current_launcher = NULL;
}

OpModule *OpModule_new(void)
{
	OpModule *self = malloc(sizeof(OpModule));
#ifdef DEBUG_FREE
	log_trace("Module New : %p\n", self);
#endif
	if(self != NULL)
		OpModule_init(self);
	return self;
}

void OpModule_set_context(OpModule *self, OpCanvaContext *ctx)
{
	if(self->ctx != NULL)
	{
		OpCanvaContext_free(self->ctx);
	}
	self->ctx = ctx;
}

void OpModule_set_Canva(OpModule *self, CanvaCtx *c)
{
	OpCanvaContext_set_Canva(self->ctx, c);
}

void OpModule_set_current_launcher(OpModule *self, OpLaunchModule *l)
{
	self->current_launcher = l;
}

OpLaunchModule *OpModule_get_current_launcher(OpModule *self)
{
	return self->current_launcher;
}

void _OpModule_add_arg_name(const char *name, OpModule *self)
{
	size_t num = OpContext_get_variable_number((OpContext*)self->ctx, name);
	OpVariable *var = OpContext_get_variable((OpContext*)self->ctx, num);
	OpModule_add_argument(self, var);
}

void OpModule_add_arguments(OpModule *self, LinkedList *list)
{
	LinkedList_do_to_all(list, (void(*)(void*, void*))_OpModule_add_arg_name, self);
}

void OpModule_add_argument(OpModule *self, OpVariable *arg)
{
	self->number_of_arguments++;
}

size_t OpModule_get_nb_argument(OpModule *self)
{
	return self->number_of_arguments;
}

void OpModule_add_to_root(OpModule *self, Op *op)
{
	log_trace("Module %p add %p to root\n", self, op);
	OpBloc_append_Op((OpBloc*)self->root, op);
}

void OpModule_duplicate_context(OpModule *self, OpCanvaContext *ctx)
{
	OpCanvaContext *newc = OpCanvaContext_new_from_other(ctx);
	OpContext_free_variables((OpContext*)newc);//Must free vars if module if declared after some variables creation in the code.
	OpModule_set_context(self, newc);
}

OpCanvaContext *OpModule_get_context(OpModule *self)
{
	return self->ctx;
}

OpCanvaBloc *OpModule_get_root(OpModule *self)
{
	return self->root;
}

int OpModule_fix_operandes(OpModule *self)
{
	return Op_fix_operandes((Op*)self->root, (OpContext*)self->ctx);
}

void OpModule_set_name(OpModule *self, const char *name)
{
	String_set_char_string(&self->name, name);
}

const String *OpModule_get_name(OpModule *self)
{
	return &self->name;
}

void OpModule_terminate(OpModule *self)
{
	OpModule_set_context(self, NULL);
	Op_free((Op*)self->root);
	self->root = NULL;
	String_finalize(&self->name);
}

void OpModule_free(OpModule *self)
{
#ifdef DEBUG_FREE
	log_trace("Module Free : %p\n", self);
#endif
	if(self != NULL)
	{
		OpModule_terminate(self);
		free(self);
	}
}

OpIsa OpLaunchModule_isa = {
		.name="LaunchModule",
		.size=sizeof(OpLaunchModule),
		.init = (void(*)(Op*))OpLaunchModule_init,
		.terminate = (void(*)(Op*))OpLaunchModule_terminate,
		.fix_operandes = (int(*)(Op*, OpContext*))OpLaunchModule_fix_operandes,
		.execute = (int(*)(Op*, OpContext*))OpLaunchModule_execute,
		.check_args = (int(*)(Op*, OpContext*))OpLaunchModule_check_args,
};

void OpLaunchModule_init(OpLaunchModule *self)
{
	Op_init(&self->super);
	self->module = NULL;
	self->parent = NULL;
	self->call_args = NULL;
	self->number_of_call_args = 0;
	self->childs = NULL;
}

void OpLaunchModule_set_parent(OpLaunchModule *self, OpCanvaContext *p)
{
	self->parent = p;
}

OpCanvaContext *OpLaunchModule_get_parent(OpLaunchModule *self)
{
	return self->parent;
}

#define OPLAUNCHMODULE_CHILDS 0

void OpLaunchModule_set_childs(OpLaunchModule *self, Op *op)
{
	OP_ADD_OPERANDE(self, op, OPLAUNCHMODULE_CHILDS);
}

void _OpLaunchModule_set_childs(OpLaunchModule *self, Op *op)
{
	OP_SET_OPERANDE(self, childs, op);
}

Op *OpLaunchModule_get_childs(OpLaunchModule *self)
{
	return self->childs;
}

int OpLaunchModule_fix_operandes(OpLaunchModule *self, OpContext *ctx)
{
	size_t i;

	if(self->super.nb_ops > OPLAUNCHMODULE_CHILDS)
	{
		_OpLaunchModule_set_childs(self, self->super.operandes[OPLAUNCHMODULE_CHILDS]);
	}
	for(i = 0; i < self->number_of_call_args; i++)
	{
		Op *arg = self->call_args[i];
		if(arg != NULL)
			Op_fix_operandes(arg, ctx);
	}
	return 0;
}

int OpLaunchModule_check_args(OpLaunchModule *self, OpContext *ctx)
{
	int ret = 0;

	if(self->number_of_call_args != self->module->number_of_arguments)
		return -1;

	return ret;
}

void _OpLaunchModule_add_call_arg(Op *op, OpLaunchModule *self)
{
	OpLaunchModule_add_call_arg(self, op);
}

int OpLaunchModule_set_call_arguments(OpLaunchModule *self, LinkedList *list)
{
	if(list != NULL)
		LinkedList_do_to_all(list, (void(*)(void*,void*))_OpLaunchModule_add_call_arg, (void*)self);
	if(self->number_of_call_args != OpModule_get_nb_argument(self->module))
		return -1;
	return 0;
}

void OpLaunchModule_add_call_arg(OpLaunchModule *self, Op *arg)
{
	self->number_of_call_args++;
	self->call_args = realloc(self->call_args, sizeof(Op*) * self->number_of_call_args);
	self->call_args[self->number_of_call_args - 1] = arg;
}

int OpLaunchModule_execute(OpLaunchModule *self, OpContext *ctx)
{
	int ret = 0;
	size_t i;
	OpModule_set_current_launcher(self->module, self);
	OpCanvaContext *c = OpCanvaContext_new_from_other(OpModule_get_context(self->module));

	for(i = 0; i < self->number_of_call_args; i++)
	{
		Op *call_arg;
		OpVariable *arg;
		call_arg = self->call_args[i];
		arg = OpContext_get_variable((OpContext*)c, i);
		Op_execute(call_arg, ctx);
		OpVariable_copy(arg, OpContext_get_current_value(ctx));
	}
	OpContext_set_running_state((OpContext*)c, (Op*)self, Run, "Ready to run module");
	ret = Op_execute((Op*)OpModule_get_root(self->module), (OpContext*)c);
	if(ret != 0 || OpContext_get_running_state((OpContext*)c) == Error)
	{
		String msg;
		String_init(&msg);
		String_append_printf(&msg, "Error during execution of module '%s'", String_get_char_string(OpModule_get_name(self->module)));
		OpContext_set_running_state(ctx, (Op*)self, Error, String_get_char_string(&msg));
		String_finalize(&msg);
	}
	OpModule_set_current_launcher(self->module, NULL);
	OpCanvaContext_free(c);

	return ret;
}

void OpLaunchModule_set_module(OpLaunchModule *self, OpModule *m)
{
	self->module = m;
}

void OpLaunchModule_terminate(OpLaunchModule *self)
{
	Op_terminate(&self->super);
	if(self->number_of_call_args > 0)
	{
		size_t i;
		for(i = 0; i < self->number_of_call_args; i++)
		{
			Op *o = self->call_args[i];
			if(o != NULL)
				Op_free(o);
		}
		free(self->call_args);
	}
	_OpLaunchModule_set_childs(self, NULL);
}

Op *OpLaunchModule_new(void)
{
	return Op_new(&OpLaunchModule_isa);
}

OpIsa OpLaunchModuleChilds_isa = {
		.name="LaunchModuleChilds",
		.size=sizeof(OpLaunchModuleChilds),
		.init = (void(*)(Op*))OpLaunchModuleChilds_init,
		.terminate = (void(*)(Op*))OpLaunchModuleChilds_terminate,
		.fix_operandes = (int(*)(Op*, OpContext*))NULL,
		.execute = (int(*)(Op*, OpContext*))OpLaunchModuleChilds_execute,
		.check_args = (int(*)(Op*, OpContext*))NULL,
};

void OpLaunchModuleChilds_init(OpLaunchModuleChilds *self)
{
	Op_init(&self->super);
	self->module = NULL;
}

int OpLaunchModuleChilds_execute(OpLaunchModuleChilds *self, OpContext *ctx)
{
	int ret = 0;

	OpLaunchModule *l = OpModule_get_current_launcher(self->module);

	Op *childs = OpLaunchModule_get_childs(l);
	OpContext *parent = (OpContext*)OpLaunchModule_get_parent(l);

	ret = Op_execute(childs, parent);

	return ret;
}

void OpLaunchModuleChilds_set_module(OpLaunchModuleChilds *self, OpModule *m)
{
	self->module = m;
}

void OpLaunchModuleChilds_terminate(OpLaunchModuleChilds *self)
{
	Op_terminate(&self->super);
}

Op *OpLaunchModuleChilds_new(void)
{
	return Op_new(&OpLaunchModuleChilds_isa);
}

OpIsa OpReturn_isa = {
		.name="Return",
		.size=sizeof(OpReturn),
		.init = (void(*)(Op*))OpReturn_init,
		.terminate = (void(*)(Op*))OpReturn_terminate,
		.fix_operandes = (int(*)(Op*, OpContext*))OpReturn_fix_operandes,
		.execute = (int(*)(Op*, OpContext*))OpReturn_execute,
		.check_args = (int(*)(Op*, OpContext*))OpReturn_check_args,
};

void OpReturn_init(OpReturn *self)
{
	Op_init(&self->super);
	self->ret = NULL;
	self->parent = NULL;
}

void _OpReturn_set_ret(OpReturn *self, Op *r)
{
	OP_SET_OPERANDE(self, ret, r);
}

#define OPRETURN_RET 0

void OpReturn_set_ret(OpReturn *self, Op *r)
{
	OP_ADD_OPERANDE(self, r, OPRETURN_RET);
}

int OpReturn_fix_operandes(OpReturn *self, OpContext *ctx)
{
	int ret = -1;
	if(self->super.nb_ops >= 1)
	{
		ret = 0;
		_OpReturn_set_ret(self, self->super.operandes[OPRETURN_RET]);
	}
	return ret;
}

int OpReturn_check_args(OpReturn *self, OpContext *ctx)
{
	int ret = -1;
	if(self->ret != NULL && self->parent != NULL)
		ret = 0;
	return ret;
}

void OpReturn_set_parent(OpReturn *self, OpContext *p)
{
	self->parent = p;
}

int OpReturn_execute(OpReturn *self, OpContext *ctx)
{
	int ret = 0;

	ret = Op_execute(self->ret, ctx);
	if(ret == 0)
	{
		OpVariable *v = OpContext_get_current_value(ctx);
		OpContext_copy_variable_to_current_value(self->parent, v);
		OpContext_set_running_state(ctx, (Op*)self, Return, "Throw Return to end the function");
	}
	else
		OpContext_set_running_state(ctx, (Op*)self, Error, "Error during execution of RETURN");

	return ret;
}

void OpReturn_terminate(OpReturn *self)
{
	Op_terminate(&self->super);
	_OpReturn_set_ret(self, NULL);
}

Op *OpReturn_new(void)
{
	return Op_new(&OpReturn_isa);
}
