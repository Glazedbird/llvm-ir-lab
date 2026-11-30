.PHONY: run

# 保留旧的快捷入口；实际构建与运行逻辑位于 practice/。
run:
	$(MAKE) -C practice/exercises/11_5_uses run
