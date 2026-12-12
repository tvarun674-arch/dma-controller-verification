def transfer(mem,src,dst,count):
    if min(src,dst,count)<0 or max(src+count,dst+count)>len(mem):
        raise ValueError("range")
    mem[dst:dst+count]=bytes(mem[src:src+count])
    return {"irq":True,"bytes":count}
