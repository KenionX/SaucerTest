declare global {
    interface Saucer {
        call(func: string, args: any[]): Promise<any>;
    }

    const saucer: Saucer | undefined;
}

interface States {
    callCpp: (func: string, args?: any[]) => Promise<any>;
}

export const states: States = {
    callCpp: function (func: string, args: any[] = []){
        return saucer!.call(func, args);
    }
}