#include "stdafx.h"
#include "FST.h"
#include <iostream>
#include <cstring>

namespace FST
{
	RELATION::RELATION(char c, short ns)
	{
		this->symbol = c;
		this->nnode = ns;
	};

	NODE::NODE()
	{
		this->n_relation = 0;
		this->relations = nullptr;
	};

	NODE::NODE(short n, RELATION rel, ...)
	{
		RELATION* temp = &rel;
		this->relations = new RELATION[n];
		this->n_relation = n;
		for (short i = 0; i < n; i++)
			this->relations[i] = *(temp + i);
	};

	FST::FST(short ns, NODE n, ...)
	{
		this->string = nullptr;
		this->position = 0;
		this->node = new NODE[ns];
		NODE* temp = &n;
		this->nstates = ns;
		this->rstates = new short[ns];
		for (short i = 0; i < ns; i++)
			this->node[i] = *(temp + i);
	}

	FST::FST(char* s, FST& fst)
	{
		this->string = s;
		this->position = 0; 
		this->node = new NODE[fst.nstates];
		NODE* temp = fst.node;
		this->nstates = fst.nstates;
		this->rstates = new short[this->nstates];
		for (short i = 0; i < this->nstates; i++)
			this->node[i] = *(temp + i);
	}

	bool execute(FST& fst)
	{
		short* rstates = fst.rstates;
		memset(rstates, -1, fst.nstates * sizeof(short));
		short lstring = strlen(fst.string);
		bool rc = true;
		for (short i = 0; i < fst.nstates; i++)
		{
			if (fst.node[i].n_relation > 0)
			{
				rc = false;
				break;
			}
		}
		if (rc) return true;

		rstates[0] = 0;
		for (short i = 0; i < lstring; i++)
		{
			for (short j = 0; j < fst.nstates; j++)
			{
				if (rstates[j] == i)
				{
					for (short k = 0; k < fst.node[j].n_relation; k++)
					{
						if (fst.node[j].relations[k].symbol == fst.string[i])
						{
							rstates[fst.node[j].relations[k].nnode] = i + 1;
						}
					}
				}
			}
		}
		return (rstates[fst.nstates - 1] == lstring);
	};
}